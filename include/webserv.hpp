/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   webserv.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 17:01:36 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/20 22:18:59 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WEBSERV_HPP
# define WEBSERV_HPP

# include <sys/socket.h>
# include <arpa/inet.h>
# include <unistd.h>
# include <iostream>
# include <errno.h>
# include <string.h>
# include <sys/epoll.h>
# include <map>
# include <fcntl.h>
# include <sys/stat.h>
# include <sstream>
# include <stdlib.h>
# include <stdio.h>
# include <fstream>
# include <vector>
# include <set>
# include <utility>
# include <sys/types.h>
# include <dirent.h>
# include <cstring>
# include <limits>
# include <sys/signal.h>
# include <sys/wait.h>
# include "Client.hpp"
# include "Parsing.hpp"

extern int running;

# define ERR_LOG(errmsg) do {\
	perror(errmsg);\
	exit(1);\
} while(0)

# define MAX_EVENTS 100

enum requestStatus {
	INCOMPLETE,
	COMPLETE,
	ERROR
};


// Request.cpp
errorType	readRequest(struct epoll_event* ev, Client& client);
errorType	getRequestHeader(Client& client, std::size_t headEnd);
int			getRequestBodyByChunked(Client& client, std::size_t headEnd);
t_location* getGoodLocation(Client& client);
errorType 	regHttpRequest(Client& client);

// errorPage.cpp
void	getStatusMsg(int code, std::string& msg);
void	sendErrorPage(int errCode, Client& client);
requestStatus 	regErrorPage(int errCode, Client& client, struct epoll_event* ev, int& epfd,  std::map<int, Client>& clients);
requestStatus	selectErrorTypeResponse(errorType& status, Client& client, struct epoll_event* ev, int& epfd,  std::map<int, Client>& clients);

// requestMethod
std::string	setHttpResponse(int code, std::string& msg, std::ostringstream& buff, std::string& safepath);
errorType	readFileData(std::string& safepath, Client& client, int code, std::string& msg);
errorType	getMethod(Client& client, const t_location* location);
errorType	postMethod(Client& client, const t_location* location);
errorType	deleteMethod(Client& client, const t_location* location);

// getMethod.cpp
std::string getSafePath(Client& client, const t_location* location);
errorType	getIndexOrAutoIndex(std::string& safepath, Client& client, const t_location* location);

// cgi.cpp
int 		isCgiRequest(Client& client, const t_location* location);
errorType	handler_cgi(Client& client, const t_location* location, int cgi_idx);

// postMethod.cpp
errorType	handlerMultipart(Client& client, const t_location* location);
errorType	saveFormData(Client& client, const t_location* location);
errorType	saveJsonData(Client& client, const t_location* location);

// writeResponse.cpp
void	doWrite(struct epoll_event* ev, int& epfd, std::map<int, Client>& clients);

// utils.cpp
std::string	joinPath(const std::string& base, std::string sub);
void		deleteEventEraseClientClose(struct epoll_event* ev, int& epfd, std::map<int, Client>& clients);
long long	hexToSize(std::string& str);
u_int32_t	ipToHex(std::string& ip);
std::string	getFileType(std::string& safepath);
errorType	switchEpollModToWrite(struct epoll_event* ev, int& epfd);
int			getHeadersKeyValue(std::string& line, Client& client);
std::string	httpTransChar(std::string& name);
std::string	urlDeconded(const std::string& src);

#endif
