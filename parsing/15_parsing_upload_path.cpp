/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   15_parsing_upload_path.cpp                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:18:23 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:57:22 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_upload_path(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	if (server.parsing_upload_path_done) {
		throw std::runtime_error("upload_path: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("upload_path: missing value" + context);
	}
	std::string value = tokens[index].value;
	validate_upload_path(value, server.root, context);
	server.upload_path = value;
	server.parsing_upload_path_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("upload_path: missing ';'" + context);
	}
	index++;
}

void ConfigParser::validate_upload_path(const std::string& path, const std::string& root, const std::string& context) {
	if (root.empty()) {
		throw std::runtime_error("upload_path: root directory not defined yet");
	}
	std::string full_path;
	if (path[0] == '/') {
		full_path = root + path;
	} else {
		full_path = root + "/" + path;
	}
	std::string read_test_path = full_path + "/.";
	std::ifstream read_test(read_test_path.c_str());
	if (read_test.fail()) {

		throw std::runtime_error("upload_path: directory '" + full_path + "' not accessible for reading" + context);
	}
	std::string temp_file = full_path + "/.webserv_write_test";
	std::ofstream write_test(temp_file.c_str());
	if (!write_test.is_open()) {
		throw std::runtime_error("upload_path: directory '" + full_path + "' not writable" + context);
	}
	write_test << "test";
	write_test.close();
	std::ifstream read_back(temp_file.c_str());
	if (!read_back.is_open()) {
		throw std::runtime_error("upload_path: cannot read back from '" + full_path + "'" + context);
	}
	read_back.close();
	std::remove(temp_file.c_str());
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_upload_path_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server) {
	std::string context = " in " + location.path;
	if (location.parsing_upload_path_done) {
		throw std::runtime_error("upload_path: already defined" + context);
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("upload_path: missing value" + context);
	}
	std::string value = tokens[index].value;
	if (!value.empty() && value[0] == '/') {
		value = value.substr(1);
	}
	std::string upload_path_location;
	if (location.path == "/") {
		upload_path_location = value;
	} else {
		upload_path_location = location.path.substr(1) + "/" + value;
	}
	validate_upload_path(upload_path_location, server.root, context);
	location.upload_path = upload_path_location;
	location.parsing_upload_path_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("upload_path: missing ';'" + context);
	}
	index++;
}
