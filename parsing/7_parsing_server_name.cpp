/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   7_parsing_server_name.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:14:35 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:14:53 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_server_name(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	if (server.parsing_server_name_done) {
		throw std::runtime_error("server_name: already defined");
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("server_name: missing value");
	}
	std::string value = tokens[index].value;
	validate_server_name(value);
	server.server_name = value;
	server.parsing_server_name_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("server_name: missing ';'");
	}
	index++;
}

void ConfigParser::validate_server_name(const std::string& name) {
	if (name.length() > 253) {
		throw std::runtime_error("server_name: too long (max 253 characters)");
	}
	for (size_t i = 0; i < name.length(); ++i) {
		char c = name[i];
		if (!(std::isalnum(c) || c == '.' || c == '-' || c == '_')) {
			throw std::runtime_error("server_name: invalid character '" + std::string(1, c) + "'");
		}
	}
	if (!std::isalnum(name[0]) || !std::isalnum(name[name.length()-1])) {
		throw std::runtime_error("server_name: must start and end with alphanumeric character");
	}
	if (name.find("..") != std::string::npos) {
		throw std::runtime_error("server_name: cannot contain '..'");
	}
}
