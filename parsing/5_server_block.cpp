/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   5_server_block.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:14:11 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:50:51 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

t_server ConfigParser::validate_server_block(const std::vector<t_token>& tokens, size_t& index, size_t& end_block, const t_config& config) {
	t_server server;
	index += 2;
	init_server_keyword(server);
	while (index < end_block) {
		if (tokens[index].type == DELIMITER) {
			index++;
			continue;
		}
		server_keyword keyword = check_server_keyword(tokens[index].value);
		switch (keyword) {
			case LISTEN:
				parsing_listen(tokens, index, server, config);
				break;
			case SERVER_NAME:
				parsing_server_name(tokens, index, server);
				break;
			case ROOT:
				parsing_root(tokens, index, server);
				break;
			case ERROR_PAGE:
				parsing_error_page(tokens, index, server);
				break;
			case CLIENT_MAX_BODY_SIZE:
				parsing_client_max_body_size(tokens, index, server);
				break;
			case ALLOW_METHODS:
				parsing_allow_methods(tokens, index, server);
				break;
			case REDIRECTION:
				parsing_redirection(tokens, index, server);
				break;
			case AUTOINDEX:
				parsing_autoindex(tokens, index, server);
				break;
			case INDEX:
				parsing_index(tokens, index, server);
				break;
			case UPLOAD_PATH:
				parsing_upload_path(tokens, index, server);
				break;
			case LOCATION:
				server.locations.push_back(parsing_location_block(tokens, index, server));
				break;
			case CGI:
				parsing_cgi(tokens, index, server);
				break;
			case UNKNOWN_KEYWORD:
				throw std::runtime_error("Unknown keyword: " + tokens[index].value);
		}
    }
	secure_parsing(server);
	return server;
}

void ConfigParser::init_server_keyword(t_server& server) {
	server.listen.ip = "";
	server.listen.port = -1;
	server.server_name = "";
	server.root = "";
	server.redirection = "";
	server.upload_path = "";
	server.client_max_body_size = 1024;
	server.autoindex = false;
	server.error_page.clear();
	server.allow_methods.clear();
	server.index.clear();
	server.locations.clear();
	server.client_max_body_size_set = false;
	server.allow_methods_set = false;
	server.autoindex_set = false;
	server.cgi.clear();
	server.cgi_enable = false;
	server.parsing_listen_done = false;
	server.parsing_server_name_done = false;
	server.parsing_root_done = false;
	server.parsing_client_max_body_size_done = false;
	server.parsing_autoindex_done = false;
	server.parsing_index_done = false;
	server.parsing_upload_path_done = false;
	server.parsing_allow_methods_done = false;
	server.parsing_redirection_done = false;
}

server_keyword ConfigParser::check_server_keyword(const std::string& keyword) {
	if (keyword == "listen") return LISTEN;
	if (keyword == "server_name") return SERVER_NAME;
	if (keyword == "root") return ROOT;
	if (keyword == "error_page") return ERROR_PAGE;
	if (keyword == "client_max_body_size") return CLIENT_MAX_BODY_SIZE;
	if (keyword == "allow_methods") return ALLOW_METHODS;
	if (keyword == "return") return REDIRECTION;
	if (keyword == "autoindex") return AUTOINDEX;
	if (keyword == "index") return INDEX;
	if (keyword == "upload_path") return UPLOAD_PATH;
	if (keyword == "location") return LOCATION;
	if (keyword == "cgi") return CGI;
	return UNKNOWN_KEYWORD;
}

void ConfigParser::secure_parsing(t_server& server) {
	if (server.listen.port == -1) {
		throw std::runtime_error("Directive 'listen' is required");
	}
	if (server.server_name.empty()) {
		throw std::runtime_error("Directive 'server_name' is required");
	}
	if (server.root.empty()) {
		throw std::runtime_error("Directive 'root' is required");
	}
	if (server.allow_methods.empty()) {
		throw std::runtime_error("Directive 'allow_methods' is required");
	}
	if (server.index.empty() && server.autoindex == false) {
		throw std::runtime_error("Either 'index' file or 'autoindex on' is required");
	}
	if (!server.index.empty() && server.autoindex == true) {
		server.autoindex = false;
	}
}
