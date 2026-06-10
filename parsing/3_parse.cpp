/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_parse.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:13:29 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:49:52 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

t_config ConfigParser::parse() {
	std::vector<t_token> tokens = get_tokens();
	validate_all_delimiters_presents(tokens);
	size_t total_server = count_server(tokens);
	return validate_all_servers(tokens, total_server);
}

std::vector<t_token> ConfigParser::get_tokens() const {
	std::vector<t_token> allTokens;
	size_t real_line_number = 1;
	for (size_t i = 0; i < _lines.size(); ++i) {
		const std::string& line = _lines[i];

		if (line.empty() || line.find("#") != std::string::npos) {
			continue ;
		}
		std::vector<t_token> lineTokens = tokenize_line(line, real_line_number);
		allTokens.insert(allTokens.end(), lineTokens.begin(), lineTokens.end());
		real_line_number++;
	}
	return allTokens;
}

std::vector<t_token> ConfigParser::tokenize_line(const std::string& line, size_t line_number) const {
	std::vector<t_token> tokens;
	std::istringstream iss(line);
	std::string word;
	bool firstToken = true;
	while (iss >> word) {
		if ((word[0] == '{' || word[0] == '}') && word.size() > 1) {
			throw std::runtime_error("Token '" + word + "' is unauthorized in webserv.conf");
		}
		if (word.size() >= 2 && word.substr(word.size() - 2) == ";;") {
			throw std::runtime_error("Token '" + word + "' is unauthorized in webserv.conf");
		}
		if (firstToken) {
			if (word == "{" || word == "}" || word == ";") {
				tokens.push_back((t_token){DELIMITER, word, line_number});
			}
			else {
				tokens.push_back((t_token){KEYWORD, word, line_number});
			}
			firstToken = false;
		}
		else {
			if (word[word.length() - 1] == ';' || word[word.length() - 1] == '{' || word[word.length() - 1] == '}') {
				std::string value = word.substr(0, word.length() - 1);
				std::string delimiter(1, word[word.length() - 1]);
				if (!value.empty()) {
					tokens.push_back((t_token){VALUE, value, line_number});
				}
				tokens.push_back((t_token){DELIMITER, delimiter, line_number});
			}
			else
				tokens.push_back((t_token){VALUE, word, line_number});
		}
	}
	return tokens;
}

size_t ConfigParser::count_server(const std::vector<t_token>& tokens) const {
	size_t total_server = 0;
	for (size_t i = 0; i < tokens.size(); ++i) {
		if (tokens[i].type == KEYWORD && tokens[i].value == "server") {
			total_server++;
		}
	}
	if (total_server == 0) {
		throw std::runtime_error("No server found");
	}
	return (total_server);
}

void ConfigParser::validate_all_delimiters_presents(const std::vector<t_token>& tokens) {
	size_t max_line = 0;
	for (size_t i = 0; i < tokens.size(); ++i) {
		if (tokens[i].line_number > max_line) {
			max_line = tokens[i].line_number;
		}
	}
	for (size_t line = 1; line <= max_line; line++) {
		std::vector<t_token> lineTokens;
		for (size_t i = 0; i < tokens.size(); i++) {
			if (tokens[i].line_number == line) {
				lineTokens.push_back(tokens[i]);
			}
		}
		if (lineTokens.empty()) {
			continue;
		}
		t_token last_token = lineTokens.back();
		if (last_token.type != DELIMITER) {
			if (last_token.value[last_token.value.size() - 1] == ';')
				throw std::runtime_error("Token value error line " + size_t_to_string(last_token.line_number) + ": delimiter is at the end of '" + last_token.value + "'");
			else
				throw std::runtime_error("Token value error line " + size_t_to_string(last_token.line_number) + ": missing delimiter ; { or } after '" + last_token.value + "'");
		}
	}
}

std::string ConfigParser::size_t_to_string(size_t n) {
    std::stringstream ss;
    ss << n;
    return ss.str();
}
