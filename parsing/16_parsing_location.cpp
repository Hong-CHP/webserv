/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   16_parsing_location.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:57:15 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:59:25 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

t_location ConfigParser::parsing_location_block(const std::vector<t_token>& tokens, size_t& index, const t_server& server) {
	t_location location;
	index++;
	if (index >= tokens.size() || tokens[index].type != VALUE) {
		throw std::runtime_error("location: missing path");
	}
	std::string path = tokens[index].value;
	validate_location_path(path, server.root);
	for (size_t i = 0; i < server.locations.size(); ++i) {
		if (server.locations[i].path == path) {
			throw std::runtime_error("location: '" + path + "' already defined");
		}
	}
	location.path = path;
	index++;
	if (index >= tokens.size() || tokens[index].value != "{") {
		throw std::runtime_error("location: missing '{'");
	}
	index++;
	size_t end_block = find_location_end_block(tokens, index);
	init_location_from_server(location, server);
	while (index != end_block) {
		if (tokens[index].type == KEYWORD) {
			parsing_location_directive(tokens, index, location, server);
		} else {
			index++;
		}
	}
	secure_parsing_location(location, server);
	return location;
}

void ConfigParser::validate_location_path(const std::string& path, const std::string& root) {
	if (root.empty()) {
		throw std::runtime_error("location: root directory not defined yet");
	}
	if (path[0] != '/') {
		throw std::runtime_error("location: path must start with '/'");
	}
}

size_t ConfigParser::find_location_end_block(const std::vector<t_token>& tokens, size_t& index) {
	size_t end_block = index;
	while (end_block < tokens.size()) {
		if (tokens[end_block].value == "}") {
			break;
		}
		end_block++;
	}
	return end_block;
}
