/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   9_parsing_error_pages.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:14:59 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:53:34 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_error_page(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	std::string context = " in server block";
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("error_page: missing error code" + context);
	}
	std::vector<int> error_codes;
	while (index < tokens.size() && tokens[index].type == VALUE) {
		std::string code_str = tokens[index].value;
		if (code_str[0] == '/' || code_str.find('.') != std::string::npos) {
			break;
		}
		int error_code = string_to_int(code_str, context);
		validate_error_code(error_code, context);
		error_codes.push_back(error_code);
		index++;
	}
	if (error_codes.empty()) {
		throw std::runtime_error("error_page: no valid error codes found" + context);
	}
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("error_page: missing error page path" + context);
	}
	std::string error_path = tokens[index].value;
	validate_error_path(error_path, server.root, context);
	for (size_t i = 0; i < error_codes.size(); ++i) {
		if (server.error_page.find(error_codes[i]) != server.error_page.end()) {
			throw std::runtime_error("error_page: code " + int_to_string(error_codes[i]) + " already defined" + context);
		}
		server.error_page[error_codes[i]] = error_path;
	}
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("error_page: missing ';'" + context);
	}
	index++;
}

int ConfigParser::string_to_int(const std::string& str, const std::string& context) {
	std::istringstream iss(str);
	int result;

	if (!(iss >> result) || !iss.eof()) {
		throw std::runtime_error("Invalid format code error: '" + str + "'" + context + ", must be a positive integer");
	}
	return result;
}

void ConfigParser::validate_error_code(int code, const std::string& context) {
	if (code < 400 || code > 512) {
		throw std::runtime_error("error_page: invalid HTTP error code " + int_to_string(code) + context);
	}
	if (!is_valid_error_code(code)) {
		throw std::runtime_error("error_page: no setting for error code " + int_to_string(code) + context);
	}
}

bool ConfigParser::is_valid_error_code(int code) {
	return (code == FORBIDDEN ||
			code == NOT_FOUND ||
			code == PAYLOAD_TOO_LARGE ||
			code == INTERNAL_ERROR);
}

void ConfigParser::validate_error_path(std::string& error_path, const std::string& root, const std::string& context) {
	if (error_path[0] != '/') {
		error_path = "/" + error_path;
	}
	size_t slash_pos = error_path.find('/', 1);
	if (slash_pos != std::string::npos) {
		if (root.empty()) {
			throw std::runtime_error("error_page: root directory not defined yet");
		}
		size_t last_slash = error_path.find_last_of('/');
		std::string copy_path = error_path.substr(0, last_slash);
		std::string full_path = root + copy_path;
		std::string read_test_path = full_path + "/.";
		std::ifstream read_test(read_test_path.c_str());
		if (read_test.fail()) {
			throw std::runtime_error("error_page: directory '" + full_path + "' not accessible for reading" + context);
		}
	}
	size_t dot_pos = error_path.find_last_of('.');
	if (dot_pos == std::string::npos) {
		throw std::runtime_error("error_page: " + error_path + " must have file extension" + context);
	}
	std::string extension = error_path.substr(dot_pos);
	if (extension != ".html") {
		throw std::runtime_error("error_page: " + error_path + " error page must be .html" + context);
	}
	size_t last_slash = error_path.find_last_of('/');
	size_t filename_start = (last_slash != std::string::npos) ? last_slash + 1 : 0;

	if (dot_pos <= filename_start) {
		throw std::runtime_error("error_page: " + error_path + " missing filename before extension" + context);
	}
}

std::string ConfigParser::int_to_string(int number) {
	std::ostringstream oss;
	oss << number;
	return oss.str();
}

// ************************************************************************** //
//                                 Location                                   //
// ************************************************************************** //

void ConfigParser::parsing_error_page_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server) {
	std::string context = " in " + location.path;
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("error_page: missing error code" + context);
	}
	location.error_page.clear();
	std::vector<int> error_codes;
	while (index < tokens.size() && tokens[index].type == VALUE) {
		std::string code_str = tokens[index].value;
		if (code_str[0] == '/' || code_str.find('.') != std::string::npos) {
			break;
		}
		int error_code = string_to_int(code_str, context);
		validate_error_code(error_code, context);
		error_codes.push_back(error_code);
		index++;
	}
	if (error_codes.empty()) {
		throw std::runtime_error("error_page: no valid error codes found" + context);
	}
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("error_page: missing error page path" + context);
	}
	std::string error_path = tokens[index].value;
	validate_error_path(error_path, server.root, context);
	for (size_t i = 0; i < error_codes.size(); ++i) {
		if (location.error_page.find(error_codes[i]) != location.error_page.end()) {
			throw std::runtime_error("error_page: code " + int_to_string(error_codes[i]) + " already defined" + context);
		}
		location.error_page[error_codes[i]] = error_path;
	}
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("error_page: missing ';'" + context);
	}
	index++;
}
