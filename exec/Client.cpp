/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 09:28:53 by hporta-c          #+#    #+#             */
/*   Updated: 2026/01/19 15:04:16 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

Client::Client(): cnnfd(-1), is_cgi(0), send_offset(0) {
	recv_buff = "";
	send_buff = "";
	cgi_output = "";
	c_request.method = "";
	c_request.path = "";
	c_request.query = "";
	c_request.version = "";
	c_request.headers.clear();
	c_request.body = "";
}

Client::Client(int fd, const sockaddr_in& caddr, t_server* server): cnnfd(fd), client_addr(caddr), server(server) {
	recv_buff = "";
	send_buff = "";
	send_offset = 0;
	is_cgi = 0;
	cgi_output = "";
	c_request.method = "";
	c_request.path = "";
	c_request.query = "";
	c_request.version = "";
	c_request.headers.clear();
	c_request.body = "";
}

Client::Client(const Client& other): cnnfd(other.cnnfd), client_addr(other.client_addr),
	recv_buff(other.recv_buff), send_buff(other.send_buff), is_cgi(other.is_cgi), cgi_output(other.cgi_output),
	server(other.server), send_offset(other.send_offset), c_request(other.c_request) {
}

Client& Client::operator=(const Client& other) {
	if (this != &other) {
		this->cnnfd = other.cnnfd;
		this->client_addr = other.client_addr;
		this->recv_buff = other.recv_buff;
		this->send_buff = other.send_buff;
		this->is_cgi = other.is_cgi;
		this->cgi_output = other.cgi_output;
		this->server = other.server;
		this->send_offset = other.send_offset;
		this->c_request = other.c_request;
	}
	return *this;
}

Client::~Client() {
}

int	Client::getCnnFd() {
	return this->cnnfd;
}

u_int32_t	Client::getClientIp() const {
	return ntohl(client_addr.sin_addr.s_addr);
}

u_int16_t	Client::getClientPort() {
	return ntohs(client_addr.sin_port);
}

void		Client::printClientIp() const {
	u_int32_t c_ip = getClientIp();
	std::cout << ((c_ip >> 24) & 0xFF) << "." << ((c_ip >> 16) & 0xFF)
			 << "." << ((c_ip >> 8) & 0xFF) << "." << ((c_ip) & 0xFF) << std::endl;
}

std::string&	Client::getRecvBuff() {
	return this->recv_buff;
}

std::string&	Client::getSendBuff() {
	return this->send_buff;
}

void	Client::resetRequest() {
	c_request.method.clear();
	c_request.path.clear();
	c_request.version.clear();
	c_request.query.clear();
	c_request.headers.clear();
	c_request.body.clear();
	send_offset = 0;
}
