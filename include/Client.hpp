/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 09:17:43 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/07 17:08:46 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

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

struct t_server;

class Client
{ 
	private:
		int					cnnfd;
		struct sockaddr_in	client_addr;
		std::string			recv_buff;		
		std::string			send_buff;
	public:
		int					is_cgi;
		std::string			cgi_output;
		t_server*			server;
		int					send_offset;
		struct s_httpRequest {
			std::string method;
			std::string path;
			std::string version;
			std::string query;
			std::map<std::string, std::string> headers;
			std::string body;
		} c_request;
		
		Client();
		Client(int fd, const sockaddr_in& caddr, t_server* server);
		Client(const Client& other);
		Client& operator=(const Client& other);
		~Client();

		// getter
		int				getCnnFd();
		u_int32_t		getClientIp() const;
		void			printClientIp() const;
		u_int16_t		getClientPort();
		std::string&	getRecvBuff();
		std::string&	getSendBuff();

		// setter
		void			resetRequest();
		
};

#endif