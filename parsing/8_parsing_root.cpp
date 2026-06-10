/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   8_parsing_root.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:14:44 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:53:37 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_root(const std::vector<t_token>& tokens, size_t& index, t_server& server) {
	if (server.parsing_root_done) {
		throw std::runtime_error("root: already defined");
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("root: missing value");
	}
	std::string root_path = tokens[index].value;
	validate_root_path(root_path, server);
	server.parsing_root_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("root: missing ';'");
	}
	index++;
}

void ConfigParser::validate_root_path(std::string& root_path, t_server& server) {
	if (root_path[0] != '.' || root_path[1] != '/')
		throw std::runtime_error("root_path: path must start with './'");
	char cwd[500];
	if (getcwd(cwd, sizeof(cwd)) == NULL)
		throw std::runtime_error("root: cannot get current working directory");
	std::string relative_path = root_path.substr(1);
	std::string working_path = cwd;
	std::string full_path = working_path + relative_path;
	std::string test_path = full_path + "/.";
	std::ifstream read_test(test_path.c_str());
	if (read_test.fail()) {
		throw std::runtime_error("root: directory '" + full_path + "' not accessible for reading");
	}
	server.root = full_path;
}
