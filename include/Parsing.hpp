/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parsing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jutocche <jutocche@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 22:08:34 by jutocche          #+#    #+#             */
/*   Updated: 2026/01/20 22:10:44 by jutocche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_HPP
# define PARSING_HPP

# include <fstream>
# include <iostream>
# include <cstring>
# include <vector>
# include <sstream>
# include <map>
# include <limits>
# include <cstdlib>
# include <unistd.h>
# include <sys/stat.h>

# define MAX_BODY_SIZE 20000000

enum errorType {
	OK,
	CREATED,
	CLIENT_DISCONNECT,
	BAD_REQUEST,
	PAYLOAD_TOO_LARGE = 413,
	FORBIDDEN = 403,
	NOT_FOUND = 404,
	METHOD_NOT_ALLOWED,
	INTERNAL_ERROR = 500
};

enum methods {
	GET,
	POST,
	DELETE
};

enum location_keyword {
	LOCATION_ERROR_PAGE,
	LOCATION_CLIENT_MAX_BODY_SIZE,
	LOCATION_ALLOW_METHODS,
	LOCATION_REDIRECTION,
	LOCATION_AUTOINDEX,
	LOCATION_INDEX,
	LOCATION_UPLOAD_PATH,
	LOCATION_CGI,
	LOCATION_UNKNOWN_KEYWORD,
	LOCATION_FORBIDDEN
};

enum server_keyword {
	LISTEN,
	SERVER_NAME,
	ROOT,
	ERROR_PAGE,
	CLIENT_MAX_BODY_SIZE,
	ALLOW_METHODS,
	REDIRECTION,
	AUTOINDEX,
	INDEX,
	UPLOAD_PATH,
	LOCATION,
	CGI,
	UNKNOWN_KEYWORD
};

enum token_type {
	KEYWORD,
	VALUE,
	DELIMITER
};

typedef struct s_listen {
	std::string					ip;
	int							port;
}								t_listen;

typedef struct s_cgi {
	std::string					extension;
	std::string					path;
}								t_cgi;

typedef struct s_location {
	std::string					root;
	std::string					path;
	std::map<int, std::string>	error_page;
	size_t						client_max_body_size;
	bool						client_max_body_size_set;
	std::vector<std::string>	allow_methods;
	bool						allow_methods_set;
	std::string					redirection;
	bool						autoindex;
	bool						autoindex_set;
	std::vector<std::string>	index;
	bool                        index_set;
	std::string					upload_path;
	std::vector<t_cgi>			cgi;
	bool						cgi_enable;
	bool						parsing_client_max_body_size_done;
	bool						parsing_autoindex_done;
	bool						parsing_index_done;
	bool						parsing_upload_path_done;
	bool						parsing_allow_methods_done;
	bool						parsing_redirection_done;
}								t_location;

struct t_server {
	t_listen					listen;
	std::string					server_name;
	std::string					root;
	std::map<int, std::string>	error_page;
	size_t						client_max_body_size;
	bool						client_max_body_size_set;
	std::vector<std::string>	allow_methods;
	bool						allow_methods_set;
	std::string					redirection;
	bool						autoindex;
	bool						autoindex_set;
	std::vector<std::string>	index;
	std::string					upload_path;
	std::vector<t_location>		locations;
	std::vector<t_cgi> 			cgi;
	bool						cgi_enable;
	bool						parsing_listen_done;
	bool						parsing_server_name_done;
	bool						parsing_root_done;
	bool						parsing_client_max_body_size_done;
	bool						parsing_autoindex_done;
	bool						parsing_index_done;
	bool						parsing_upload_path_done;
	bool						parsing_allow_methods_done;
	bool						parsing_redirection_done;
};

typedef struct s_config {
	std::vector<t_server>		servers;
}								t_config;

typedef struct s_token {
	token_type					type;
	std::string					value;
	size_t						line_number;
}								t_token;

class ConfigParser {
	private:
		std::vector<std::string> _lines;
		//3_parse.cpp
		std::vector<t_token> tokenize_line(const std::string& line, size_t line_number) const;
		size_t count_server(const std::vector<t_token>& tokens) const;
		void validate_all_delimiters_presents(const std::vector<t_token>& tokens);
		std::string size_t_to_string(size_t n);
		//4
		t_config validate_all_servers(const std::vector<t_token>& tokens, size_t& total_server);
		size_t validate_end_block(const std::vector<t_token>& tokens, size_t& index) const;
		//5
		t_server validate_server_block(const std::vector<t_token>& tokens, size_t& index, size_t& end_block, const t_config& config);
		void init_server_keyword(t_server& server);
		server_keyword check_server_keyword(const std::string& keyword);
		void secure_parsing(t_server& server);
		//6
		void parsing_listen(const std::vector<t_token>& tokens, size_t& index, t_server& server, const t_config& config);
		void validate_listen(const std::string& value, t_server& server, const t_config& config);
		bool is_valid_ip(const std::string& ip);
		int string_to_int_listen(const std::string& str);
		void listen_not_used_before(const t_config& config, const t_server& server, const std::string& port_str) const;
		//7
		void parsing_server_name(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void validate_server_name(const std::string& name);
		//8
		void parsing_root(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void validate_root_path(std::string& root_path, t_server& server);
		//9
		void parsing_error_page(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		int string_to_int(const std::string& str, const std::string& context);
		void validate_error_code(int code, const std::string& error_path);
		bool is_valid_error_code(int code);
		void validate_error_path(std::string& error_path, const std::string& root, const std::string& context);
		std::string int_to_string(int number);
		void parsing_error_page_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server);
		//10
		void parsing_client_max_body_size(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		size_t string_to_size_t(const std::string& str, const std::string& context);
		void parsing_client_max_body_size_location(const std::vector<t_token>& tokens, size_t& index, t_location& location);
		//11
		void parsing_allow_methods(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void parsing_allow_methods_location(const std::vector<t_token>& tokens, size_t& index, t_location& location);
		//12
		void parsing_redirection(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void validate_redirection_url(const std::string& value, const std::string& context);
		void validate_redirection_path(const std::string& path, const std::string& root, const std::string& context);
		void parsing_redirection_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server);
		//13
		void parsing_autoindex(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void parsing_autoindex_location(const std::vector<t_token>& tokens, size_t& index, t_location& location);
		//14
		void parsing_index(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void validate_index_file(const std::string& filename, const std::string& root, const std::string& context);
		void parsing_index_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server);
		//15
		void parsing_upload_path(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void validate_upload_path(const std::string& path, const std::string& root, const std::string& context);
		void parsing_upload_path_location(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server);
		//16
		t_location parsing_location_block(const std::vector<t_token>& tokens, size_t& index, const t_server& server);
		void validate_location_path(const std::string& path, const std::string& root);
		size_t find_location_end_block(const std::vector<t_token>& tokens, size_t& index);
		//17
		void init_location_from_server(t_location& location, const t_server& server);
		void parsing_location_directive(const std::vector<t_token>& tokens, size_t& index, t_location& location, const t_server& server);
		location_keyword check_location_keyword(const std::string& keyword);
		void secure_parsing_location(t_location& location, const t_server& server);
		//18
		void parsing_cgi(const std::vector<t_token>& tokens, size_t& index, t_server& server);
		void parsing_cgi_location(const std::vector<t_token>& tokens, size_t& index, t_location& location);
	public:
		//2_constructors.cpp
		ConfigParser();
		ConfigParser(const std::string& filename);
		ConfigParser(const ConfigParser& copy);
		ConfigParser& operator=(const ConfigParser& other);
		~ConfigParser();
		//3_parse.cpp
		t_config parse();
		std::vector<t_token> get_tokens() const;
};
//1_validate.cpp
void validate_arguments(int argc, char **argv);

#endif
