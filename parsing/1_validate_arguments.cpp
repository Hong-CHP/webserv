/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   1_validate.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 21:13:05 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 21:48:43 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing.hpp"

void validate_arguments(int argc, char **argv) {
	if (argc != 2) {
		throw std::invalid_argument("Error: Usage: ./webserv *.conf");
	}
	if (argv[1] == NULL) {
		throw std::invalid_argument("Error: File name empty");
	}
	std::string filename(argv[1]);
	if (filename.length() < 5 || filename.substr(filename.length() - 5) != ".conf") {
		throw std::invalid_argument("Error: Wrong extension file .conf");
	}
	std::ifstream file(filename.c_str());
	if (!file.is_open()) {
		throw std::runtime_error("Error: Cannot open file: " + filename);
	}
}
