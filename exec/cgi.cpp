/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cgi.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 09:31:23 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/23 11:15:38 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

int isCgiRequest(Client& client, const t_location* location) {
	if (!location || !location->cgi_enable)
		return -1;
	std::string safePath = getSafePath(client, location);
	if (safePath.empty())
		return -1;
	std::size_t dot = safePath.find_last_of(".");
	if (dot == std::string::npos)
		return -1;
	std::string cgi_ext = safePath.substr(dot);
	size_t i = 0;
	for (; i < location->cgi.size(); ++i) {
		if (cgi_ext == location->cgi[i].extension) {
			if (access(location->cgi[i].path.c_str(), X_OK) == 0) {
				return i;
			}
		}
	}
	return -1;
}

void	initCgiEnvs(Client& client, std::vector<std::string>& envs) {
	envs.push_back("REQUEST_METHOD=" + client.c_request.method);
	envs.push_back("QUERY_STRING=" + client.c_request.query);
	envs.push_back("CONTENT_LENGTH=" + client.c_request.headers["content-length"]);
	envs.push_back("CONTENT_TYPE=" + client.c_request.headers["content-type"]);
	envs.push_back("SCRIPT_NAME=" + client.c_request.path);
	envs.push_back("SERVER_PROTOCOL=" + client.c_request.version);
}

errorType	handler_cgi(Client& client, const t_location* location, int cgi_idx) {
	std::vector<std::string> envs;
	initCgiEnvs(client, envs);

	std::string scriptpath = getSafePath(client, location);
	if (scriptpath.empty())
        return INTERNAL_ERROR;
	char* argv[] = {const_cast<char*>(location->cgi[cgi_idx].path.c_str()),
					const_cast<char*>(scriptpath.c_str()),
					NULL};
	std::vector<char*> envp;
	for (size_t i = 0; i < envs.size(); ++i)
		envp.push_back(const_cast<char*>(envs[i].c_str()));
	envp.push_back(NULL);

	char sendbuff[4096] = {0};
	int n = 0;
	int status = 0;

	int pipeone[2];
	int pipetwo[2];
	std::string buff = client.c_request.body;
	size_t buffSize = buff.size();
	if (pipe(pipeone) == -1 || pipe(pipetwo) == -1)
		return INTERNAL_ERROR;
	pid_t pid = fork();
	if (pid < 0) {
		close (pipeone[0]);
		close (pipeone[1]);
		close (pipetwo[0]);
		close (pipetwo[1]);
		return INTERNAL_ERROR;
	}
	if (pid == 0) {
		std::string dir = scriptpath.substr(0, scriptpath.find_last_of("/"));
		chdir(dir.c_str());
		if (client.c_request.method == "POST") {
			close(pipeone[1]);
			dup2(pipeone[0], STDIN_FILENO);
			close(pipeone[0]);
		}
		close(pipetwo[0]);
		dup2(pipetwo[1], STDOUT_FILENO);
		close(pipetwo[1]);
		execve(argv[0], argv, envp.data());
		perror("execve CGI failed");
		exit(1);
	} else {
		if (client.c_request.method == "POST") {
			close(pipeone[0]);
			write(pipeone[1], buff.c_str(), buffSize);
			close(pipeone[1]);
		}
		close(pipetwo[1]);
		while ((n = read(pipetwo[0], sendbuff, sizeof(sendbuff))) > 0)
			client.cgi_output.append(sendbuff, n);
		close(pipetwo[0]);
		waitpid(pid, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
			std::size_t pos = client.cgi_output.find("\n\n");
			if (pos == std::string::npos)
				return INTERNAL_ERROR;
			std::string cgiHeader = client.cgi_output.substr(0, pos);
			pos += 4;
			std::string contentBody = client.cgi_output.substr(pos);
			std::string cgiType = "text/html";
			std::istringstream tmp(cgiHeader);
			std::string line;
			while (std::getline(tmp, line)) {
				if (line.find("Content-Type:") == 0) {
					cgiType = line.substr(13);
					while (!cgiType.empty() && (cgiType[0] == ' ' || cgiType[0] == '\t'))
						cgiType.erase(0, 1);
					break ;
				}
			}
			std::ostringstream cgiResponse;
			cgiResponse << "HTTP/1.1 200 OK\r\n";
			cgiResponse << "Content-Type: "<< cgiType << "\r\n";
			cgiResponse << "Content-Length: " << contentBody.size() << "\r\n";
			cgiResponse << "\r\n";
			cgiResponse << contentBody;
			client.getSendBuff() = cgiResponse.str();
			return OK;
		}
		return INTERNAL_ERROR;
	}
}
