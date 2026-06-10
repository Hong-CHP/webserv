/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   13_parsing_autoindex.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:16:55 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:56:15 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_autoindex(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	if (server.parsing_autoindex_done) {
		throw std::runtime_error("autoindex: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("autoindex: missing value" + context);
	}
	std::string value = tokens[index].value;
	if (value != "on" && value != "off") {
		throw std::runtime_error("autoindex: wrong value, must be 'on' or 'off'" + context);
	}
	server.autoindex = (value == "on");
	server.autoindex_set = true;
	server.parsing_autoindex_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("autoindex: token after '" + tokens[index-1].value + "' must be ';'" + context);
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("autoindex: missing ';'" + context);
	}
	index++;
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_autoindex_location(const std::vector<t_token>& tokens, size_t& index, t_location& location) {
	std::string context = " in " + location.path;
	if (location.parsing_autoindex_done) {
		throw std::runtime_error("autoindex: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("autoindex: missing value" + context);
	}
	std::string value = tokens[index].value;
	if (value != "on" && value != "off") {
		throw std::runtime_error("autoindex: wrong value, must be 'on' or 'off'" + context);
	}
	location.autoindex = (value == "on");
	location.autoindex_set = true;
	location.parsing_autoindex_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("autoindex: token after '" + tokens[index-1].value + "' must be ';'" + context);
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("autoindex: missing ';'" + context);
	}
	index++;
}
