/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   18_parsing_cgi.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:19:46 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:06:57 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_cgi(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("cgi: missing extension" + context);
	}
	std::string extension = tokens[index].value;
	if (extension[0] != '.') {
		throw std::runtime_error("cgi: extension must start with '.'" + context);
    }
    index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
        throw std::runtime_error("cgi: missing interpreter" + context);
    }
	std::string interpreter = tokens[index].value;
	if (access(interpreter.c_str(), X_OK) != 0) {
		throw std::runtime_error("cgi: interpreter'" + interpreter + "' not found or not executable" + context);
	}
	for (size_t i = 0; i < server.cgi.size(); ++i) {
		if (server.cgi[i].extension == extension) {
			throw std::runtime_error("cgi: extension '" + extension + "' already defined" + context);
		}
	}
	t_cgi cgi;
	cgi.extension = extension;
	cgi.path = interpreter;
	server.cgi.push_back(cgi);
	server.cgi_enable = true;

	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("cgi: token after '" + tokens[index-1].value + "' must be ';'" + context);
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("cgi: missing ';'" + context);
	}
	index++;
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_cgi_location(const std::vector<t_token>& tokens, size_t& index, t_location& location) {
	std::string context = " in " + location.path;
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("cgi: missing extension" + context);
	}
	std::string extension = tokens[index].value;
	if (extension[0] != '.') {
		throw std::runtime_error("cgi: extension must start with '.'" + context);
    }
    index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
        throw std::runtime_error("cgi: missing interpreter" + context);
    }
	std::string interpreter = tokens[index].value;
	if (access(interpreter.c_str(), X_OK) != 0) {
		throw std::runtime_error("cgi: interpreter '" + interpreter + "' not found or not executable" + context);
	}
	for (size_t i = 0; i < location.cgi.size(); ++i) {
		if (location.cgi[i].extension == extension) {
			throw std::runtime_error("cgi: extension '" + extension + "' already defined" + context);
		}
	}
	t_cgi cgi;
	cgi.extension = extension;
	cgi.path = interpreter;
	location.cgi.push_back(cgi);
	location.cgi_enable = true;

	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("cgi: token after '" + tokens[index-1].value + "' must be ';'" + context);
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("cgi: missing ';'" + context);
	}
	index++;
}
