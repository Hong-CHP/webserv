/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   11_parsing_allow_methods.cpp                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:53:09 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:53:27 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_allow_methods(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	if (server.parsing_allow_methods_done) {
		throw std::runtime_error("allow_methods: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("allow_methods: missing value" + context);
	}
	while (index < tokens.size() && tokens[index].type == VALUE) {
		std::string method = tokens[index].value;
		if (method != "GET" && method != "POST" && method != "DELETE") {
			throw std::runtime_error("allow_methods: invalid HTTP method '" + method + "'" + context);
		}
		for (size_t i = 0; i < server.allow_methods.size(); ++i) {
			if (server.allow_methods[i] == method) {
				throw std::runtime_error("allow_methods: method " + method + " already defined" + context);
			}
		}
		server.allow_methods.push_back(method);
		index++;
	}
	server.allow_methods_set = true;
	server.parsing_allow_methods_done = true;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("allow_methods: missing ';'" + context);
	}
	index++;
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_allow_methods_location(const std::vector<t_token>& tokens, size_t& index, t_location& location) {
	std::string context = " in " + location.path;
	if (location.parsing_allow_methods_done) {
		throw std::runtime_error("allow_methods: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("allow_methods: missing value" + context);
	}
	location.allow_methods.clear();
	while (index < tokens.size() && tokens[index].type == VALUE) {
		std::string method = tokens[index].value;
		if (method != "GET" && method != "POST" && method != "DELETE") {
			throw std::runtime_error("allow_methods: invalid HTTP method '" + method + "'" + context);
		}
		for (size_t i = 0; i < location.allow_methods.size(); ++i) {
			if (location.allow_methods[i] == method) {
				throw std::runtime_error("allow_methods: method " + method + " already defined" + context);
			}
		}
		location.allow_methods.push_back(method);
		index++;
	}
	location.allow_methods_set = true;
	location.parsing_allow_methods_done = true;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("allow_methods: missing ';'" + context);
	}
	index++;
}
