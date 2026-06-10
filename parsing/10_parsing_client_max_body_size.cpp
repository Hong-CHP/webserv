/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   10_parsing_client_max_body_size.cpp                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:15:16 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:31:33 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_client_max_body_size(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	if (server.parsing_client_max_body_size_done) {
		throw std::runtime_error("client_max_body_size: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("client_max_body_size: missing value" + context);
	}
	std::string value = tokens[index].value;

	for (size_t i = 0; i < value.size(); ++i) {
		if (!std::isdigit(value[i])) {
			throw std::runtime_error("client_max_body_size: must be only numeric and positive" + context);
		}
	}
	size_t size = string_to_size_t(value, context);
	if (size == 0) {
		throw std::runtime_error("client_max_body_size: cannot be 0" + context);
	}
	if (size < 1024) {
		throw std::runtime_error("client_max_body_size: minimum 1KB" + context);
	}

	if (size > MAX_BODY_SIZE || size > 1073741824) {
		throw std::runtime_error("client_max_body_size: maximum value exceeded, check .hpp" + context);
	}
	server.client_max_body_size = size;
	server.client_max_body_size_set = true;
	server.parsing_client_max_body_size_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("client_max_body_size: token after '" + tokens[index-1].value + "' must be ';'" + context);
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("client_max_body_size: missing ';'" + context);
	}
	index++;
}

size_t ConfigParser::string_to_size_t(const std::string& str, const std::string& context) {
	std::istringstream iss(str);
	size_t result;
	if (!(iss >> result) || !iss.eof()) {
		throw std::runtime_error("Invalid size: " + str + context);
	}
	return result;
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_client_max_body_size_location(const std::vector<t_token>& tokens, size_t& index, t_location& location) {
	std::string context = " in " + location.path;
	if (location.parsing_client_max_body_size_done) {
		throw std::runtime_error("client_max_body_size: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("client_max_body_size: missing value" + context);
	}
	std::string value = tokens[index].value;

	for (size_t i = 0; i < value.size(); ++i) {
		if (!std::isdigit(value[i])) {
			throw std::runtime_error("client_max_body_size: must be only numeric and positive" + context);
		}
	}
	size_t size = string_to_size_t(value, context);
	if (size == 0) {
		throw std::runtime_error("client_max_body_size: cannot be 0" + context);
	}
	if (size < 1024) {
		throw std::runtime_error("client_max_body_size: minimum 1KB" + context);
	}

	if (size > MAX_BODY_SIZE || size > 1073741824) {
		throw std::runtime_error("client_max_body_size: maximum value exceeded, check .hpp" + context);
	}
	location.client_max_body_size = size;
	location.client_max_body_size_set = true;
	location.parsing_client_max_body_size_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("client_max_body_size: token after '" + tokens[index-1].value + "' must be ';'" + context);
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("client_max_body_size: missing ';'" + context);
	}
	index++;
}
