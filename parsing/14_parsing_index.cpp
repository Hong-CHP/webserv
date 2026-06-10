/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   14_parsing_index.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:18:17 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:30:53 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_index(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	if (server.parsing_index_done) {
		throw std::runtime_error("index: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("index: missing value" + context);
	}
	while (index < tokens.size() && tokens[index].type == VALUE) {
		std::string value = tokens[index].value;
		validate_index_file(value, server.root, context);
		server.index.push_back(value);
		index++;
	}
	server.parsing_index_done = true;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("index: missing ';'" + context);
	}
	index++;
}

void ConfigParser::validate_index_file(const std::string& filename, const std::string& root, const std::string& context) {
	std::string full_path;
	if (root.empty()) {
		throw std::runtime_error("index: root directory not defined yet");
	}
	full_path = root + "/" + filename;
	std::ifstream file(full_path.c_str());
	if (!file.is_open()) {
		throw std::runtime_error("index: file '" + full_path + "' does not exist or is not readable" + context);
	}
	file.seekg(0, std::ios::end);
	if (file.fail() && !file.eof()) {
		throw std::runtime_error("index: '" + full_path + "' is not a valid file" + context);
	}
	size_t dot_pos = filename.find_last_of('.');
	if (dot_pos == std::string::npos) {
		throw std::runtime_error("index: file '" + filename + "' has no extension" + context);
	}
	std::string extension = filename.substr(dot_pos);
	if (extension != ".html" && extension != ".htm" && extension != ".php") {
		throw std::runtime_error("index: unsupported file type '" + extension + "'" + context);
	}
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_index_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server) {
	std::string context = " in " + location.path;
	if (location.parsing_index_done) {
		throw std::runtime_error("index: " + location.path + " already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("index: " + location.path + " missing value" + context);
	}
	location.index.clear();
	while (index < tokens.size() && tokens[index].type == VALUE) {
		std::string value = tokens[index].value;
		std::string index_path_location;
		if (location.path == "/") {
			index_path_location = value;
		} else {
			index_path_location = location.path.substr(1) + "/" + value;
		}
		validate_index_file(index_path_location, server.root, context);
		location.index.push_back(value);
		index++;
	}
	location.parsing_index_done = true;
	location.index_set = true;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("index: " + location.path + " missing ';'" + context);
	}
	index++;
}
