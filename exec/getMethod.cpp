/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getMethod.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 15:39:50 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/20 22:12:10 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

errorType	generateAutoIndex(std::string& safepath, Client& client) {
	DIR *dir = opendir(safepath.c_str());
	if (!dir) {
		if (errno == EACCES)
			return FORBIDDEN;
		return NOT_FOUND;
	}
	std::ostringstream html;
	html << "<html><head><title>Index of " << safepath << "</title></head>";
	html << "<body><h1>Index of " << safepath << "</h1><ul>";
	struct dirent *dirContent;
	while ((dirContent = readdir(dir)) != NULL) {
		std::string name = dirContent->d_name;
		if (name == "." || name == "..")
			continue ;
		std::string display = httpTransChar(name);
		std::string pathDisplay = safepath + display;
		struct stat filestat;
		if (stat(pathDisplay.c_str(), &filestat) == 0 && S_ISDIR(filestat.st_mode))
			display += "/";
		html << "<li><a href=\"" << display << "\">" << display << "</li>";
	}
	closedir(dir);
	html << "</ul></body></html>";
	std::string msg = "Ok";
	client.getSendBuff() = setHttpResponse(200, msg, html, safepath);
	return OK;
}

errorType	getIndexOrAutoIndex(std::string& safepath, Client& client, const t_location* location) {
	struct stat fileStat;
	std::string msg;
	if (location) {
		if (location->index.size() != 0) {
			for (size_t i = 0; i < location->index.size(); ++i) {
				std::string newPath = joinPath(safepath, location->index[i]);
				if (stat(newPath.c_str(), &fileStat) == 0) {
					getStatusMsg(200, msg);
					return readFileData(newPath, client, 200, msg);
				}
			}
		}
		if (location->autoindex) {
			return generateAutoIndex(safepath, client);
		}
	}
	if (client.server->index.size() != 0) {
		for (size_t i = 0; i < client.server->index.size(); ++i) {
			std::string newPath = joinPath(safepath, client.server->index[i]);
			if (stat(newPath.c_str(), &fileStat) == 0) {
				getStatusMsg(200, msg);
				return readFileData(newPath, client, 200, msg);
			}
		}
	}
	if (client.server->autoindex) {
		return generateAutoIndex(safepath, client);
	}
	return FORBIDDEN;
}

std::string getSafePath(Client& client, const t_location* location) {
	std::string root = "";
	std::string relpath = "";
	if (location && !location->root.empty()) {
		root = location->root;
		if (location->path == "/")
			relpath = client.c_request.path;
		else
			relpath = client.c_request.path.substr(location->path.size());
	}
	else {
		if (client.server->root.empty()) {
			return "";
		}
		root = client.server->root;
		relpath = client.c_request.path;
	}
	if (relpath.empty())
		relpath = "/";
	if (relpath.find("..") != std::string::npos)
		return "";
	return root + relpath;
}
