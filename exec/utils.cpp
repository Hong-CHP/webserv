/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 11:33:38 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/23 11:13:11 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

std::string	joinPath(const std::string& base, std::string sub) {
	if ((!base.empty() && base[base.size() - 1] == '/')
		|| (!base.empty() && base[base.size() - 1] != '/' && sub[0] == '/'))
		return base + sub;
	return base + "/" + sub;
}

void	deleteEventEraseClientClose(struct epoll_event* ev, int& epfd, std::map<int, Client>& clients) {
	epoll_ctl(epfd, EPOLL_CTL_DEL, ev->data.fd, NULL);
	clients.erase(ev->data.fd);
	close(ev->data.fd);
}

long long		hexToSize(std::string& str) {
	std::string idx = "0123456789abcdef";
	long long	ret = 0;

	for (size_t i = 0; i < str.size(); i++) {
		char c = std::tolower(str[i]);
		size_t found = idx.find(c);
		if (found == std::string::npos)
			return -1;
		ret = ret * 16 + found;
	}
	return ret;
}

u_int32_t	ipToHex(std::string& ip) {
	std::vector<int>	octets;
	int num = 0;
	for (size_t i = 0; i <= ip.size(); ++i) {
		if (i == ip.size() || ip[i] == '.') {
			octets.push_back(num);
			num = 0;
		} else
			num = num * 10 + (ip[i] - '0');
	}
	uint32_t res = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
	return htonl(res);
}

std::string getFileType(std::string& safepath) {
	std::map<std::string, std::string> mimeTypes;
    mimeTypes[".html"] = "text/html";
    mimeTypes[".htm"] = "text/html";
    mimeTypes[".css"] = "text/css";
    mimeTypes[".js"] = "application/javascript";
    mimeTypes[".json"] = "application/json";
    mimeTypes[".png"] = "image/png";
    mimeTypes[".jpg"] = "image/jpeg";
    mimeTypes[".jpeg"] = "image/jpeg";
    mimeTypes[".gif"] = "image/gif";
    mimeTypes[".txt"] = "text/plain";
    mimeTypes[".svg"] = "image/svg+xml";
    mimeTypes[".ico"] = "image/x-icon";
	std::size_t dot = safepath.find_last_of(".");
	if (dot == std::string::npos)
		return "text/html";
	std::string ext = safepath.substr(dot);
	std::map<std::string, std::string>::iterator it = mimeTypes.find(ext);
	if (it != mimeTypes.end())
		return it->second;
	else
		return "application/octet-stream";
}

errorType	switchEpollModToWrite(struct epoll_event* ev, int& epfd) {
	ev->events = EPOLLOUT | EPOLLET;
	if (epoll_ctl(epfd, EPOLL_CTL_MOD, ev->data.fd, ev) == -1)
	{
		perror("epoll_ctl modify to EPOLLOUT failed");
		return INTERNAL_ERROR;
	}
	return OK;
}

void	toLowerKey(std::string& str) {
	int i = 0;
	while (str[i]) {
		if (str[i] >= 'A' && str[i] <= 'Z')
			str[i] += 32;
		i++;
	}
}

int	getHeadersKeyValue(std::string& line, Client& client) {
	std::size_t colon = line.find(":");
	if (colon == std::string::npos) {
		perror("request format");
		return 0;
	}
	std::string key = line.substr(0, colon);
	std::string value = line.substr(colon + 1);
	toLowerKey(key);
	while (!value.empty() && value[0] == ' ')
		value.erase(0, 1);
	client.c_request.headers[key] = value;
	return 1;
}

std::string	httpTransChar(std::string& name) {
	std::string display;
	for (size_t i = 0; i < name.size(); ++i) {
		switch (name[i])
		{
		case '&':
			display += "&amp";
			break;
		case '<':
			display += "&lt";
			break;
		case '>':
			display += "&gt";
			break;
		case '"':
			display += "&quote";
			break;
		case '\'':
			display += "&#39";
			break;
		default:
			display += name[i];
			break;
		}
	}
	return display;
}

std::string	urlDeconded(const std::string& src) {
	std::string dst;
	for (size_t i = 0; i < src.size(); ++i) {
		if (src[i] == '+' ) {
			dst += ' ';
		} else if (src[i] == '%') {
			if (i + 2 >= src.size())
				return "";
			std::string num = src.substr(i + 1, 2);
			std::cout << "num for url decode is: " << num << std::endl;
			long long val = hexToSize(num);
			std::cout << "val for url decode is: " << val << std::endl;
			if (val < 0)
				dst += '%';
			dst += static_cast<char>(val);
			i += 2;
		}
		else
			dst += src[i];
	}
	return dst;
}
