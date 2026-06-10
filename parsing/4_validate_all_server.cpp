/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   4_validate_all_server.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:14:15 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:50:03 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

t_config ConfigParser::validate_all_servers(const std::vector<t_token>& tokens, size_t& total_server) {
	t_config config;
	size_t i = 0;
	size_t j = 1;

	while (i < tokens.size() && j <= total_server) {
		if (tokens[i].type != KEYWORD || tokens[i].value != "server") {
			throw std::runtime_error("Error: wrong starting server block with '" + tokens[i].value  + "'");
		}
		else {
			size_t end_block = validate_end_block(tokens, i);
			t_server server = validate_server_block(tokens, i, end_block, config);
			config.servers.push_back(server);
			i = end_block + 1;
			j++;
		}
	}
	if (i != tokens.size()) {
		throw std::runtime_error("Error: tokens outside server block");
	}
	return config;
}

size_t ConfigParser::validate_end_block(const std::vector<t_token>& tokens, size_t& index) const {
	int brace_count = 0;
	bool found_opening_brace = false;

	for (size_t end_block = index; end_block < tokens.size(); ++end_block) {
		if (tokens[end_block].value == "{") {
			brace_count++;
			found_opening_brace = true;
		}
		if (tokens[end_block].value == "}") {
			brace_count--;
		}
		if (found_opening_brace && brace_count == 0) {
			return end_block;
		}
	}
	throw std::runtime_error("A block, server or location, is not closed");
}
