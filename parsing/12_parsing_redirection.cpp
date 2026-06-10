/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   12_parsing_redirection.cpp                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:17:00 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:55:33 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_redirection(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	if (server.parsing_redirection_done) {
		throw std::runtime_error("redirection: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("redirection: missing value" + context);
	}
	std::string value = tokens[index].value;

	if (value.find("http://") == 0 || value.find("https://") == 0) {
		validate_redirection_url(value, context);
	}
	else if (value[0] == '/') {
		validate_redirection_path(value, server.root, context);
	}
	else {
		throw std::runtime_error("return: must be an url (http://) or a path (/dir)" + context);
	}
	server.redirection = value;
	server.parsing_redirection_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("redirection: missing ';'" + context);
	}
	index++;
}

void ConfigParser::validate_redirection_url(const std::string& value, const std::string& context) {
	if (value.empty()) {
		throw std::runtime_error("return: empty target" + context);
	}
	if (value.find("http://") == 0) {
		if (value.length() <= 7) {
			throw std::runtime_error("return: " + value + " incomplete URL after http://" + context);
		}
	}
	else if (value.find("https://") == 0) {
		if (value.length() <= 8) {
			throw std::runtime_error("return: " + value + " incomplete URL after https://" + context);
		}
	}
	else {
		throw std::runtime_error("return: " + value + " URL must start with http:// or https://" + context);
	}
	size_t last_dot = value.find_last_of('.');
	if (last_dot == std::string::npos) {
		throw std::runtime_error("return: " + value + " URL must have a domain extension" + context);
	}
	std::string extension = value.substr(last_dot);
	if (extension != ".com" && extension != ".fr" && extension != ".org" &&
		extension != ".net" && extension != ".io") {
		throw std::runtime_error("return: " + value + " unsupported domain extension" + context);
	}

	if (value.find(' ') != std::string::npos) {
		throw std::runtime_error("return: " + value + " URL cannot contain spaces" + context);
	}
}

void ConfigParser::validate_redirection_path(const std::string& path, const std::string& root, const std::string& context) {
	if (root.empty()) {
		throw std::runtime_error("return: root directory not defined yet");
	}
	if (path[0] != '/') {
		throw std::runtime_error("return: path " + path + " must start with '/'" + context);
	}
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_redirection_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server) {
	std::string context = " in " + location.path;
	if (location.parsing_redirection_done) {
		throw std::runtime_error("redirection: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("redirection: missing value" + context);
	}
	std::string value = tokens[index].value;

	if (value.find("http://") == 0 || value.find("https://") == 0) {
		validate_redirection_url(value, context);
	}
	else if (value[0] == '/') {
		validate_redirection_path(value, server.root, context);
	}
	else {
		throw std::runtime_error("return: '" + value + "' must be an url (http://) or a path (/dir)" + context);
	}
	location.redirection = value;
	location.parsing_redirection_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("redirection: missing ';'" + context);
	}
	index++;
}
