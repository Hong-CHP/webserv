/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   6_parsing_listen.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:14:22 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:04:33 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void ConfigParser::parsing_listen(const std::vector<t_token>& tokens, size_t& index, t_server& server, const t_config& config) {
	if (server.parsing_listen_done) {
		throw std::runtime_error("listen: already defined");
	}
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("listen: missing value");
	}
	std::string value = tokens[index].value;
	validate_listen(value, server, config);
	server.parsing_listen_done = true;
	index++;
	if (index >= tokens.size() || tokens[index].type != DELIMITER) {
		throw std::runtime_error("listen: token after '" + tokens[index-1].value + "' must be ';'");
	}
	if (index >= tokens.size() || tokens[index].value != ";") {
		throw std::runtime_error("listen: missing ';'");
	}
	index++;
}

void ConfigParser::validate_listen(const std::string& value, t_server& server, const t_config& config) {
	size_t colon_pos = value.find(':');

	if (colon_pos != std::string::npos) {
		server.listen.ip = value.substr(0, colon_pos);
		if (!is_valid_ip(server.listen.ip)) {
			throw std::runtime_error("listen: invalid ip " + server.listen.ip);
		}
		std::string port_str = value.substr(colon_pos + 1);
		server.listen.port = string_to_int_listen(port_str);
		listen_not_used_before(config, server, port_str);
	} else {
		server.listen.ip = "127.0.0.1";
		std::string port_str = value;
		server.listen.port = string_to_int_listen(value);
		listen_not_used_before(config, server, port_str);
	}
	if (server.listen.port <= 0 || server.listen.port > 65535) {
		throw std::runtime_error("listen: invalid port " + value);
	}
}

bool ConfigParser::is_valid_ip(const std::string& ip) {
	int a, b, c, d;
	char dot1, dot2, dot3;
	std::istringstream iss(ip);

	if (!(iss >> a >> dot1 >> b >> dot2 >> c >> dot3 >> d))
		return false;
	if (dot1 != '.' || dot2 != '.' || dot3 != '.')
		return false;
	if (!iss.eof())
		return false;
	if (a < 0 || a > 255 || b < 0 || b > 255 ||
		c < 0 || c > 255 || d < 0 || d > 255)
		return false;
	return true;
}

int ConfigParser::string_to_int_listen(const std::string& str) {
	std::istringstream iss(str);
	int result;

	if (!(iss >> result) || !iss.eof()) {
		throw std::runtime_error("Invalid format: '" + str + "' must be something like '0.0.0.0:0000 or 0000'");
	}
	return result;
}

void ConfigParser::listen_not_used_before(const t_config& config, const t_server& server, const std::string& port_str) const {
	for (size_t i = 0; i < config.servers.size(); ++i) {
		if (config.servers[i].listen.port == server.listen.port &&
			config.servers[i].listen.ip == server.listen.ip) {
				if (config.servers[i].listen.ip == "") {
					throw std::runtime_error("listen: ip empty with port '" + port_str + "' already defined in a previous server");
				} else {
					throw std::runtime_error("listen: ip '" + server.listen.ip + "' with port '" + port_str + "' already defined in a previous server");
				}
		}
	}
}
