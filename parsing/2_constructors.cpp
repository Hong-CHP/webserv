/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_constructors.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:13:11 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:53:52 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

ConfigParser::ConfigParser() {

}

ConfigParser::ConfigParser(const std::string& filename) {
	std::ifstream file(filename.c_str());
	if (!file.is_open()) {
		throw std::runtime_error("Cannot open file: " + filename);
	}
	std::string line;
	while (std::getline(file, line)) {
		_lines.push_back(line);
	}
	file.close();
}

ConfigParser::ConfigParser(const ConfigParser& copy) : _lines(copy._lines) {

}

ConfigParser& ConfigParser::operator=(const ConfigParser& other) {
	if (this != &other) {
		_lines = other._lines;
	}
	return *this;
}

ConfigParser::~ConfigParser() {

}


