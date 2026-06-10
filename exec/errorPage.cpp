/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errorPage.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 17:14:13 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/15 11:59:13 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

void	getStatusMsg(int code, std::string& msg) {
	switch (code)
	{
	case 200:
		msg = "Ok";
		break;
	case 201:
		msg = "Created";
		break;
	case 303:
		msg = "See other";
		break;
	case 400:
		msg = "Bad reequest";	
		break;
	case 413:
		msg = "Payload too large";	
		break;
	case 500:
		msg = "Internal server error";	
		break;
	case 403:
		msg = "Forbidden";	
		break;
	case 404:
		msg = "Not found";	
		break;
	case 405:
		msg = "Method not allowed";	
		break;
	default:
		msg = "Error";
		break;
	}
}

std::string	defaultErrPage(int errCode) {
	std::string msg;
	getStatusMsg(errCode, msg);
	std::ostringstream	errContent;
	errContent << "<html><head><title>" << errCode << " " << msg << "</title></head>"
			<< "<body><h1>" << errCode << " " << msg << "</h1></body></html>";
	return errContent.str();
}

void	sendErrorPage(int errCode, Client& client) {
	std::string errBody = "";
	std::string errMsg;
	getStatusMsg(errCode, errMsg);
	if (client.server->error_page.count(errCode)) {
		std::string errPath = client.server->error_page[errCode];
		if (!errPath.empty()) {
			errPath = client.server->root + errPath;
			if (readFileData(errPath, client, errCode, errMsg) == OK)
				return ;
		}
	}
	std::ostringstream response;
	errBody = defaultErrPage(errCode);
	response << "HTTP/1.1 " << errCode << " " << errMsg << "\r\n";
	response << "Content-Length: " << errBody.size() << "\r\n";	
	response << "Content-Type: text/html\r\n";
	response << "\r\n";
	response << errBody;
	client.getSendBuff() = response.str();
}

requestStatus	regErrorPage(int errCode, Client& client, struct epoll_event* ev, int& epfd,  std::map<int, Client>& clients) {
	sendErrorPage(errCode, client);
	client.getRecvBuff().clear();
	client.resetRequest();
	if (switchEpollModToWrite(ev, epfd) != OK) {
		deleteEventEraseClientClose(ev, epfd, clients);
		return ERROR;
	}
	return COMPLETE;
}

requestStatus	selectErrorTypeResponse(errorType& status, Client& client, struct epoll_event* ev, int& epfd,  std::map<int, Client>& clients) {
	if (status == NOT_FOUND) {
		return regErrorPage(404, client, ev, epfd, clients);
	} else if (status == FORBIDDEN)
		return regErrorPage(403, client, ev, epfd, clients);
	else if (status == BAD_REQUEST)
		return regErrorPage(400, client, ev, epfd, clients);
	else if (status == INTERNAL_ERROR)
		return regErrorPage(500, client, ev, epfd, clients);
	else if (status == PAYLOAD_TOO_LARGE)
		return regErrorPage(413, client, ev, epfd, clients);
	else if (status == METHOD_NOT_ALLOWED)
		return regErrorPage(405, client, ev, epfd, clients);
	deleteEventEraseClientClose(ev, epfd, clients);
    return ERROR;
}