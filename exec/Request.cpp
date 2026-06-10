/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 11:29:55 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/23 11:23:56 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

errorType readRequest(struct epoll_event* ev, Client& client) {
	char buf[4096] = {0};
	int len = 0;
	len = recv(ev->data.fd, buf, sizeof(buf), 0);
	if (len > 0) {
		client.getRecvBuff().append(buf, len);
		return OK;
	}
	else if (len == 0) {
		return CLIENT_DISCONNECT;
	} else {
		perror("recv failed");
		return INTERNAL_ERROR;
	}
}

errorType	getRequestHeader(Client& client, std::size_t headEnd) {
	std::string header = client.getRecvBuff().substr(0, headEnd);
	std::istringstream hStream(header);
	std::string line = "";
	std::getline(hStream, line);
	std::size_t pos = line.find_last_not_of('\r');
	if (pos != std::string::npos)
		line.erase(pos + 1);
	else
		line.clear();
	if (line.empty())
		return BAD_REQUEST;
	std::istringstream reqLine(line);
	if (!(reqLine >> client.c_request.method >> client.c_request.path >> client.c_request.version)) {
		perror("request first line format");
		return BAD_REQUEST;
	}
	while (std::getline(hStream, line)) {
		pos = line.find_last_not_of('\r');
		if (pos != std::string::npos)
			line.erase(pos + 1);
		else
			line.clear();
		if (line.empty())
			break ;
		if (!getHeadersKeyValue(line, client))
			return BAD_REQUEST;
	}
	return OK;
}

int		getRequestBodyByChunked(Client& client, std::size_t headEnd) {
	std::string body;
	if (client.getRecvBuff().size() > headEnd + 4)
		body = client.getRecvBuff().substr(headEnd + 4);
	else
		return 0;
	size_t pos = 0;
	while (1) {
		std::size_t found = body.find("\r\n", pos);
		if (found == std::string::npos)
			return 0;
		std::string lineContent = body.substr(pos, found - pos);
		std::size_t ext = lineContent.find(";");
		if (ext != std::string::npos)
			lineContent = lineContent.substr(0, ext);
		long long chunkSize = hexToSize(lineContent);
		if (chunkSize == -1) {
			perror("chunk size format");
			return -1;
		}
		pos = found + 2;
		if (chunkSize == 0) {
			while (pos < body.size()) {
				found = body.find("\r\n", pos);
				if (found == std::string::npos)
					return 0;
				if (found == pos) {
					pos += 2;
					return pos;
				}
				std::string tLine = body.substr(pos, found - pos);
				if (!getHeadersKeyValue(tLine, client))
					return -1;
				pos = found + 2;
			}
			return 0;
		}
		if ((pos + chunkSize + 2) > body.size())
			return 0;
		client.c_request.body.append(body, pos, chunkSize);
		pos += chunkSize;
		if (body.compare(pos, 2, "\r\n") != 0)
			return -1;
		pos += 2;
	}
	return pos;
}

void	extractRequestPath(Client& client) {
	std::size_t pos = client.c_request.path.find("?");
	if (pos != std::string::npos) {
		client.c_request.query = client.c_request.path.substr(pos + 1);
		client.c_request.path = client.c_request.path.erase(pos);
	}
	else
		client.c_request.query.clear();
}

t_location* getGoodLocation(Client& client) {
	t_location *best = NULL;
	t_location *defaultBest = NULL;
	for (size_t i = 0; i < client.server->locations.size(); ++i) {
		if (client.server->locations[i].path == "/")
			defaultBest = &client.server->locations[i];
		if (client.c_request.path.compare(0, client.server->locations[i].path.size(), client.server->locations[i].path) == 0)
		{
			if (!best || client.server->locations[i].path.size() > best->path.size())
				best = &client.server->locations[i];
		}
	}
	if (best)
		return best;
	if (defaultBest)
		return defaultBest;
	return NULL;
}

bool isAllowMethods(const t_location* location, const t_server* server, const std::string& method) {
	if (location && location->allow_methods_set) {
		for (size_t i = 0; i < location->allow_methods.size(); ++i) {
			if (method == location->allow_methods[i])
				return true;
		}
		return false;
	}
	if (server->allow_methods_set) {
		for (size_t i = 0; i < server->allow_methods.size(); ++i) {
			if (method == server->allow_methods[i])
				return true;
		}
		return false;
	}
	return true;
}

errorType regHttpRequest(Client& client) {
	errorType status = OK;
	if (client.c_request.version != "HTTP/1.1")
		return BAD_REQUEST;
	if (client.c_request.version == "HTTP/1.1" && !client.c_request.headers.count("host"))
		return BAD_REQUEST;

	extractRequestPath(client);
	t_location* location = getGoodLocation(client);
	if (location && location->client_max_body_size_set && client.c_request.body.size() > location->client_max_body_size)
		return PAYLOAD_TOO_LARGE;
	client.is_cgi = isCgiRequest(client, location);
	if (isAllowMethods(location, client.server, client.c_request.method)) {
		if (client.is_cgi >= 0)
			return handler_cgi(client, location, client.is_cgi);
		if (client.c_request.method == "GET") {
			status = getMethod(client, location);
		}
		else if (client.c_request.method == "POST")
		{
			if (!location)
				return NOT_FOUND;
			status = postMethod(client, location);
		}
		else if (client.c_request.method == "DELETE")
		{
			if (!location)
				return NOT_FOUND;
			status = deleteMethod(client, location);
		}
		return status;
	}
	else
		return METHOD_NOT_ALLOWED;
	return OK;
}
