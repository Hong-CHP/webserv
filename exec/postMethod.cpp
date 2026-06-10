/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   postMethod.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 09:29:35 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/20 22:12:19 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

errorType extractMultipartByPart(Client& client, std::string& boundary, std::string& uploadPath) {
	size_t pos = 0;
	bool fileSaved = false;
	std::string& body = client.c_request.body;
	while (1) {
		std::size_t partStart = body.find(boundary, pos);
		if (partStart == std::string::npos) {
			return BAD_REQUEST;
		}
		partStart += boundary.size();
		if (body.substr(partStart, 2) == "--")
			break ;
		if (body.substr(partStart, 2) == "\r\n")
			partStart += 2;
		std::size_t partEnd = body.find(boundary, partStart);
		if (partEnd == std::string::npos)
			return BAD_REQUEST;
		std::string partContent = body.substr(partStart, partEnd - partStart);
		std::size_t filenamePos = partContent.find("filename=\"");
		if (filenamePos == std::string::npos) {
			pos = partEnd;
			continue ;
		}
		filenamePos += 10;
		size_t end = partContent.find('"', filenamePos);
		if (end == std::string::npos)
			return BAD_REQUEST;
		std::string filename = partContent.substr(filenamePos, end - filenamePos);
		std::string fullname;
		fullname = joinPath(uploadPath, filename);
		std::size_t contentPos = partContent.find("\r\n\r\n");
		if (contentPos == std::string::npos)
			return BAD_REQUEST;
		std::size_t contentS = contentPos + 4;
		std::size_t contentL = partContent.size() - contentS;

		if (contentL >= 2 && partContent[partContent.size() - 2] == '\r'
			&& partContent[partContent.size() - 1] == '\n')
			contentL -= 2;
		std::vector<char> rawContent(contentL);
		memcpy(&rawContent[0], partContent.c_str() + contentS, contentL);

		std::ofstream uploadFile;
		uploadFile.open(fullname.c_str(), std::ofstream::binary);
		if (!uploadFile.is_open())
			return NOT_FOUND;
		uploadFile.write(&rawContent[0], rawContent.size());
		uploadFile.close();
		fileSaved = true;
		pos = partEnd;
	}
	if (fileSaved)
		return CREATED;
	return BAD_REQUEST;
}

errorType	handlerMultipart(Client& client, const t_location* location) {
	size_t bpos = client.c_request.headers["content-type"].find("boundary=");
	if (bpos == std::string::npos)
		return BAD_REQUEST;
	std::string boundary = "--" + client.c_request.headers["content-type"].substr(bpos + 9);
	std::size_t semi = boundary.find(";");
	if (semi != std::string::npos)
		boundary = boundary.substr(0, semi);
	if (!location->upload_path.empty() && !location->cgi_enable) {
		std::string uploadPath;
		if (!location->root.empty())
			uploadPath = joinPath(location->root, location->upload_path);
		else if (!client.server->root.empty())
			uploadPath = joinPath(client.server->root, location->upload_path);
		else
			return NOT_FOUND;
		struct stat filestat;
		if (stat(uploadPath.c_str(), &filestat) != 0) {
			std::cerr << "errno = " << errno << std::endl;
			return NOT_FOUND;
		}
		if (!S_ISDIR(filestat.st_mode))
			return NOT_FOUND;
		errorType res = extractMultipartByPart(client, boundary, uploadPath);
		std::string msg;
		if (res == CREATED) {
			getStatusMsg(201, msg);
			std::string sendBd = "<h1>Upload successful</h1>";
			std::ostringstream sendBuff;
			sendBuff << "HTTP/1.1 201 Created\r\n"
    				<< "Content-Type: text/html\r\n"
    				<< "Content-Length: " << sendBd.size() << "\r\n"
    				<< "\r\n"
    				<< sendBd;
    		client.getSendBuff() = sendBuff.str();
			return CREATED;
		} else
			return res;

	}
	return FORBIDDEN;
}

errorType	saveFormData(Client& client, const t_location* location) {
	std::string savePath;
	if (!location->root.empty())
		savePath = joinPath(location->root, location->path);
	else if (!client.server->root.empty())
		savePath = joinPath(client.server->root, location->path);
	else
		return NOT_FOUND;
	std::string redirectLocation = location->path;
	savePath += "/dataForm.txt";
	size_t pos = 0;
	std::map<std::string, std::string> formData;
	while (pos < client.c_request.body.size()) {
		std::size_t amp = client.c_request.body.find("&", pos);
		if (amp == std::string::npos)
			amp = client.c_request.body.size();
		std::string pair = client.c_request.body.substr(pos, amp - pos);
		std::size_t equal = pair.find("=");
		std::string key = pair.substr(0, equal);
		std::string value = pair.substr(equal + 1);
		value = urlDeconded(value);
		if (key == "_redirect")
			redirectLocation = value;
		formData[key] = value;
		pos = amp + 1;
	}
	std::ofstream file;
	file.open(savePath.c_str(), std::ofstream::binary | std::ofstream::app);
	if (!file.is_open())
		return INTERNAL_ERROR;
	for(std::map<std::string, std::string>::iterator it = formData.begin(); it != formData.end(); ++it) {
		file << it->first << "=" << it->second << "\n";
	}
	file << "----------\n";
	file.close();
	client.getSendBuff() =
        "HTTP/1.1 303 See Other\r\n"
        "Location: " + redirectLocation + "\r\n"
        "Content-Length: 0\r\n"
        "\r\n";
	return CREATED;
}

errorType	saveJsonData(Client& client, const t_location* location) {
	std::string savePath;
	if (!location->root.empty())
		savePath = joinPath(location->root, location->path);
	else if (!client.server->root.empty())
		savePath = joinPath(client.server->root, location->path);
	else
		return NOT_FOUND;
	savePath += "/data.json";
	std::ofstream uploadFile(savePath.c_str(), std::ofstream::out);
	if (!uploadFile.is_open())
		return INTERNAL_ERROR;
	uploadFile << client.c_request.body;
	uploadFile.close();
	client.getSendBuff() =
        "HTTP/1.1 201 Created\r\n"
		"Content-Type: application/json\r\n"
        "Content-Length: 0\r\n"
        "\r\n";
	return CREATED;
}
