/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   writeResponse.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 14:23:07 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/20 22:12:53 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

errorType	sendResponse(Client& client) {
	const char *sendBuff = client.getSendBuff().c_str();
	int totalL = client.getSendBuff().size();
	int remain = totalL - client.send_offset;

	if (remain <= 0)
		return OK;

	int sent = send(client.getCnnFd(), sendBuff + client.send_offset, remain, 0);
	if (sent > 0) {
		client.send_offset += sent;
		return OK;
	}
	else if (sent < 0)
		return INTERNAL_ERROR;
	else
		return CLIENT_DISCONNECT;
}

void	doWrite(struct epoll_event* ev, int& epfd, std::map<int, Client>& clients) {
	Client& client = clients[ev->data.fd];

	if (sendResponse(client) != OK) {
		deleteEventEraseClientClose(ev, epfd, clients);
		return ;
	}

	std::map<std::string, std::string>::iterator it;
	it = client.c_request.headers.find("Connection");
	if (it != client.c_request.headers.end() && it->second == "close") {
		std::cout << "CONNECTION CLOSE" << std::endl;
		deleteEventEraseClientClose(ev, epfd, clients);
		return ;
	}
	client.getRecvBuff().clear();
	client.getSendBuff().clear();
	client.send_offset = 0;
	client.resetRequest();

	ev->events = EPOLLIN;
	if (epoll_ctl(epfd, EPOLL_CTL_MOD, ev->data.fd, ev) == -1) {
		perror("epoll_ctl modify to EPOLLIN failed");
		close(ev->data.fd);
		clients.erase(ev->data.fd);
	}
}
