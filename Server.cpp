/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 17:02:18 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/23 10:58:45 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"
#include "Parsing.hpp"

int running = 1;

void	signal_handle(int signum) {
	(void)signum;
	running = 0;
}

void	init_listen_fd(std::vector<int>& listenFds, std::vector<t_server>& servers, std::map<int, t_server*>& listenServer)
{
	for (size_t i = 0; i < servers.size(); i++)
	{
		int lfd = socket(AF_INET, SOCK_STREAM, 0);
		if (lfd == -1)
			ERR_LOG("fail to socket");
		int on = 1;
		if (setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
			close(lfd);
			ERR_LOG("fail to set socket option");
		}

		int flag = fcntl(lfd, F_GETFL);
		flag |= O_NONBLOCK;
		fcntl(lfd, F_SETFL, flag);

		struct sockaddr_in serv_addr;
		bzero(&serv_addr, sizeof(serv_addr));
		serv_addr.sin_family = AF_INET;
		serv_addr.sin_port = htons(servers[i].listen.port);
		if (!servers[i].listen.ip.empty())
			serv_addr.sin_addr.s_addr = ipToHex(servers[i].listen.ip);
		else
			serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
		if (bind(lfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
			close(lfd);
			ERR_LOG("fail to bind");
		}
		if (listen(lfd, 128) == -1) {
			close(lfd);
			ERR_LOG("fail to listen");
		}
		listenFds.push_back(lfd);
		listenServer[lfd] = &servers[i];
	}
}

void	doAccept(int& lfd, int& epfd, std::map<int, Client>& clients, std::map<int, t_server*>& listenServer) {
	t_server *server = listenServer[lfd];
	if (!server) {
		perror("server data missing");
		return ;
	}
	struct sockaddr_in client_addr;
	socklen_t client_addr_L = sizeof(client_addr);
	int cnnfd = accept(lfd, (struct sockaddr*)&client_addr, &client_addr_L);
	if (cnnfd == -1) {
		perror("accept failed");
		return ;
	}

	int flag = fcntl(cnnfd, F_GETFL);
	flag |= O_NONBLOCK;
	fcntl(cnnfd, F_SETFL, flag);

	struct epoll_event ev;
	ev.data.fd = cnnfd;
	ev.events = EPOLLIN;
	if (epoll_ctl(epfd, EPOLL_CTL_ADD, cnnfd, &ev) == -1)
	{
		perror("epoll add client connect fd failed, epoll wait for another connection");
		close(cnnfd);
		return ;
	}

	clients[cnnfd] = Client(cnnfd, client_addr, server);
}

requestStatus	doRead(struct epoll_event* ev, int& epfd, std::map<int, Client>& clients) {
	Client& client = clients[ev->data.fd];
	errorType res;
	res = readRequest(ev, client);
	if (res != OK) {
		deleteEventEraseClientClose(ev, epfd, clients);
		return ERROR;
	}
	while (!client.getRecvBuff().empty() && (client.getRecvBuff()[0] == '\r' || client.getRecvBuff()[0] == '\n')) {
		client.getRecvBuff().erase(0, 1);
	}
	while (1) {
		std::size_t headEnd = client.getRecvBuff().find("\r\n\r\n");
		if (headEnd == std::string::npos)
			return INCOMPLETE;
		res = getRequestHeader(client, headEnd);
		if (res != OK)
			return selectErrorTypeResponse(res, client, ev, epfd, clients);
		bool bodyComplete = false;
		size_t totalLen = headEnd + 4;
		bool normal = client.c_request.headers.count("content-length");
		bool chunked = client.c_request.headers.count("transfer-encoding");
		if(chunked) {
			if (client.c_request.headers["transfer-encoding"] != "chunked")
				return regErrorPage(500, client, ev, epfd, clients);
			int len = getRequestBodyByChunked(client, headEnd);
			if (len == 0)
				return INCOMPLETE;
			else if (len == -1)
				return regErrorPage(400, client, ev, epfd, clients);
			bodyComplete = true;
			totalLen += len;
		}
		else if (normal) {
			size_t len = atoi(client.c_request.headers["content-length"].c_str());
			if (client.getRecvBuff().size() < headEnd + 4 + len)
				return INCOMPLETE;
			client.c_request.body = client.getRecvBuff().substr(headEnd + 4, len);
			bodyComplete = true;
			totalLen += len;
		} else
			bodyComplete = true;
		if (!bodyComplete)
			return INCOMPLETE;
		if (client.server->client_max_body_size_set && totalLen > client.server->client_max_body_size)
			return regErrorPage(413, client, ev, epfd, clients);
		errorType reqStatus = regHttpRequest(client);
		if (reqStatus != OK && reqStatus != CREATED)
			return selectErrorTypeResponse(reqStatus, client, ev, epfd, clients);
		client.getRecvBuff().erase(0, totalLen);
		client.resetRequest();
		bodyComplete = false;
		normal = false;
		chunked = false;
		if (client.getRecvBuff().empty())
			break ;
	}
	if (switchEpollModToWrite(ev, epfd) == INTERNAL_ERROR)
	{
		deleteEventEraseClientClose(ev, epfd, clients);
		return ERROR;
	}
	return COMPLETE;
}

void	epollRun(int& epfd, std::map<int, Client>& clients, std::vector<int>& listenFds, std::map<int, t_server*>& listenServer) {
	struct epoll_event evs[MAX_EVENTS];
	while (running) {
		int nfds = epoll_wait(epfd, evs, MAX_EVENTS, -1);
		if (nfds == -1) {
			if (errno == EINTR)
				continue ;
			perror("epoll wait failed");
			return ;
		}
		for (int i = 0; i < nfds; ++i) {
			bool isListenFd = false;
			for (size_t j = 0; j < listenFds.size(); ++j) {
				if (evs[i].data.fd == listenFds[j]) {
					doAccept(listenFds[j], epfd, clients, listenServer);
					isListenFd = true;
					break;
				}
			}
			if (isListenFd)
				continue ;
			if (evs[i].events & EPOLLIN) {
				requestStatus status = doRead(&evs[i], epfd, clients);
				if (status == ERROR) {
					continue ;
				}
				else if (status == INCOMPLETE)
					continue ;
			}
			if (evs[i].events & EPOLLOUT) {
				doWrite(&evs[i], epfd, clients);
			}
		}
	}
}

int main(int argc, char **argv)
{
	if (argc != 2)
		ERR_LOG("Please enter one cnfigure file as argument");
	signal(SIGINT, signal_handle);
	signal(SIGTERM, signal_handle);

	t_config config;
	std::vector<t_server> servers;
	try {
		validate_arguments(argc, argv);
		ConfigParser parser(argv[1]);
		config = parser.parse();
	} catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
	servers = config.servers;

	std::cout << "============ Webserv started ============" << std::endl;
	for (size_t i = 0; i < config.servers.size(); ++i) {
		std::cout << "  ✅ server '" << config.servers[i].server_name
				<< "' listening on " << config.servers[i].listen.ip
				<< ":" << config.servers[i].listen.port << std::endl;
	}
	std::cout << "Press Ctrl+C to stop..." << std::endl;

	std::vector<int> listenFds;
	std::map<int, t_server*> listenServer;
	init_listen_fd(listenFds, servers, listenServer);
	int epfd = epoll_create(1);
	if (epfd == -1)
		ERR_LOG("epoll create failed");

	for (size_t i = 0; i < listenFds.size(); i++) {
		struct epoll_event ev;
		ev.events = EPOLLIN;
		ev.data.fd = listenFds[i];
		if (epoll_ctl(epfd, EPOLL_CTL_ADD, listenFds[i], &ev) == -1)
			ERR_LOG("epoll fd add failed");
	}
	std::map<int, Client> clients;
	epollRun(epfd, clients, listenFds, listenServer);

	for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it) {
		close(it->first);
		it->second.resetRequest();
		it->second.getRecvBuff().clear();
		it->second.getSendBuff().clear();
	}
	clients.clear();
	for (size_t i = 0; i < listenFds.size(); ++i)
		close(listenFds[i]);
	listenFds.clear();
	servers.clear();
	listenServer.clear();
	close(epfd);
	return (0);
}
