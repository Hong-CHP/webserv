/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   17_init_and_parsing_location.cpp                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:19:31 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:00:12 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::init_location_from_server(t_location& location, const t_server& server) {
	location.error_page = server.error_page;
	location.client_max_body_size = server.client_max_body_size;
	location.allow_methods = server.allow_methods;
	location.redirection = server.redirection;
	location.autoindex = server.autoindex;
	location.index = server.index;
	location.upload_path = server.upload_path;
	location.client_max_body_size_set = false;
	location.allow_methods_set = false;
	location.autoindex_set = false;
	location.index_set = false;
	location.cgi_enable = false;
	location.cgi.clear();
	location.parsing_client_max_body_size_done = false;
	location.parsing_autoindex_done = false;
	location.parsing_index_done = false;
	location.parsing_upload_path_done = false;
	location.parsing_allow_methods_done = false;
	location.parsing_redirection_done = false;
}

void ConfigParser::parsing_location_directive(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server) {
	location_keyword keyword = check_location_keyword(tokens[index].value);
	switch (keyword) {
		case LOCATION_ERROR_PAGE:
			parsing_error_page_location(tokens, index, location, server);
			break;
		case LOCATION_CLIENT_MAX_BODY_SIZE:
			parsing_client_max_body_size_location(tokens, index, location);
			break;
		case LOCATION_ALLOW_METHODS:
			parsing_allow_methods_location(tokens, index, location);
			break;
		case LOCATION_REDIRECTION:
			parsing_redirection_location(tokens, index, location, server);
			break;
		case LOCATION_AUTOINDEX:
			parsing_autoindex_location(tokens, index, location);
			break;
		case LOCATION_INDEX:
			parsing_index_location(tokens, index, location, server);
			break;
		case LOCATION_UPLOAD_PATH:
			parsing_upload_path_location(tokens, index, location, server);
			break;
		case LOCATION_CGI:
			parsing_cgi_location(tokens, index, location);
			break;
		case LOCATION_UNKNOWN_KEYWORD:
			throw std::runtime_error("Unknown keyword: '" + tokens[index].value + "' in location");
		case LOCATION_FORBIDDEN:
			throw std::runtime_error("listen, server_name or root must be declared out of location ");
	}
}

location_keyword ConfigParser::check_location_keyword(const std::string& keyword) {
	if (keyword == "listen" || keyword == "server_name" || keyword == "root") return LOCATION_FORBIDDEN;
	if (keyword == "error_page") return LOCATION_ERROR_PAGE;
	if (keyword == "client_max_body_size") return LOCATION_CLIENT_MAX_BODY_SIZE;
	if (keyword == "allow_methods") return LOCATION_ALLOW_METHODS;
	if (keyword == "return") return LOCATION_REDIRECTION;
	if (keyword == "autoindex") return LOCATION_AUTOINDEX;
	if (keyword == "index") return LOCATION_INDEX;
	if (keyword == "upload_path") return LOCATION_UPLOAD_PATH;
	if (keyword == "cgi") return LOCATION_CGI;
	return LOCATION_UNKNOWN_KEYWORD;
}

void ConfigParser::secure_parsing_location(t_location& location, const t_server& server) {
	if (!location.allow_methods_set && !server.allow_methods_set) {
		throw std::runtime_error("location " + location.path + ": 'allow_methods' not defined (neither in location nor server)");
	}
	if (server.index.empty() && server.autoindex == false && location.index.empty() && location.autoindex == false) {
		throw std::runtime_error("Index and autoindex not defined neither in location nor server");
	}
	if (!location.index.empty() && location.autoindex == true && location.index_set == true) {
		location.autoindex = false;
	}
	if (!location.index.empty() && location.autoindex == true && location.index_set == false) {
		location.index.clear();
	}
}
