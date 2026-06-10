/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   requestMethod.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 11:47:15 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/23 11:14:21 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

std::string	setHttpResponse(int code, std::string& msg, std::ostringstream& buff, std::string& safepath) {
	std::string mime = getFileType(safepath);
	std::ostringstream response;
	response << "HTTP/1.1 " << code << " " << msg << "\r\n";
	response << "Content-Length: " << buff.str().size() << "\r\n";
	response << "Content-Type: " << mime << "\r\n";
	response << "\r\n";
	response << buff.str();
	return response.str();
}

errorType	readFileData(std::string& safepath, Client& client, int code, std::string& msg) {
	std::ifstream file;
	std::ostringstream fileBuff;
	file.open(safepath.c_str(), std::ifstream::binary);
	if (!file.is_open()) {
		perror("file open failed");
		if (errno == EACCES)
			return FORBIDDEN;
		return NOT_FOUND;
	}
	fileBuff << file.rdbuf();
	client.getSendBuff() = setHttpResponse(code, msg, fileBuff, safepath);
	file.close();
	return OK;
}

errorType	getMethod(Client& client, const t_location* location) {
	if (location && !location->redirection.empty() && location->redirection != "")
	{
		std::ostringstream response;
		response << "HTTP/1.1 " << 302 << " " << "Found" << "\r\n";
		response << "Location: " << location->redirection << "\r\n";
		response << "Content-Length: 0\r\n";
		response << "Content-Type: text/html\r\n";
		response << "\r\n";
		client.getSendBuff() = response.str();
		return OK;
	}
	std::string safePath = getSafePath(client, location);
	if (safePath.empty())
		return NOT_FOUND;
	struct stat fileStat;
	std::string msg;
	if (stat(safePath.c_str(), &fileStat) != 0) {
		// perror ("file read failed");
		if (errno == ENOENT || errno == ENOTDIR) {
			return NOT_FOUND;
		}
		return FORBIDDEN;
	}
	if (S_ISREG(fileStat.st_mode)) {
		getStatusMsg(200, msg);
		return readFileData(safePath, client, 200, msg);
	} else if (S_ISDIR(fileStat.st_mode)) {
		return getIndexOrAutoIndex(safePath, client, location);
	}
	return FORBIDDEN;
}

errorType	postMethod(Client& client, const t_location* location) {
	if (!client.c_request.headers.count("content-type"))
		return BAD_REQUEST;
	std::string contentType = client.c_request.headers["content-type"];
	if (contentType.find("multipart/form-data") == 0)
		return handlerMultipart(client, location);
	else if (contentType.compare("application/x-www-form-urlencoded") == 0)
		return saveFormData(client, location);
	else if (contentType.compare("application/json") == 0)
		return saveJsonData(client, location);
	return BAD_REQUEST;
}

errorType	deleteMethod(Client& client, const t_location* location) {
	std::string safePath = getSafePath(client, location);
	if (safePath.empty())
		return NOT_FOUND;
	struct stat delFile;
	if (stat(safePath.c_str(), &delFile) != 0) {
		// perror("file read failed");
		if (errno == ENOENT || errno == ENOTDIR)
			return NOT_FOUND;
		return FORBIDDEN;
	}
	if (remove(safePath.c_str()) != 0) {
		if (errno == EACCES)
			return FORBIDDEN;
		return INTERNAL_ERROR;
	}
	std::string msg;
	getStatusMsg(200, msg);
	std::string sendBd = "<h1>Delete successful</h1>";
	std::ostringstream sendBuff(sendBd);
	client.getSendBuff() = setHttpResponse(200, msg, sendBuff, safePath);
	return OK;
}
