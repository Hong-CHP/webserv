# ================================
# VARIABLES AND CONFIGURATION
# ================================

# Executable
NAME = webserv

# Directory
OBJS_DIR = objects

# Sources files
SRCS = parsing/1_validate_arguments.cpp \
	parsing/2_constructors.cpp \
	parsing/3_parse.cpp \
	parsing/4_validate_all_server.cpp \
	parsing/5_server_block.cpp \
	parsing/6_parsing_listen.cpp \
	parsing/7_parsing_server_name.cpp \
	parsing/8_parsing_root.cpp \
	parsing/9_parsing_error_pages.cpp \
	parsing/10_parsing_client_max_body_size.cpp \
	parsing/11_parsing_allow_methods.cpp \
	parsing/12_parsing_redirection.cpp \
	parsing/13_parsing_autoindex.cpp \
	parsing/14_parsing_index.cpp \
	parsing/15_parsing_upload_path.cpp \
	parsing/16_parsing_location.cpp \
	parsing/17_init_and_parsing_location.cpp \
	parsing/18_parsing_cgi.cpp \
	exec/Client.cpp \
	exec/Request.cpp \
	exec/requestMethod.cpp \
	exec/writeResponse.cpp \
	exec/utils.cpp \
	exec/errorPage.cpp \
	exec/getMethod.cpp \
	exec/postMethod.cpp \
	exec/cgi.cpp \
	Server.cpp

# Object files (objects/<path>.o)
OBJS = $(SRCS:%.cpp=$(OBJS_DIR)/%.o)

INCLUDE = -I include

# Compilation and flags
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 $(INCLUDE)

# Output settings (colors)
GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
YELLOW = \033[0;33m
NC = \033[0m
BOLD_UNDERLINE = \033[1;4m

# ================================
# COMPILATION
# ================================

# Default target
all: $(NAME)

# Link the executable
$(NAME): $(OBJS)
	@printf "$(BLUE)🔗 Linking $(NAME)$(NC)\n"
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@printf "$(GREEN)$(BOLD_UNDERLINE)✓ Compilation successfully completed !$(NC)\n"

# Compile each .o from .c (preserving folders, handling dots)
$(OBJS_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	@printf "$(YELLOW)🔨 Compilation of $<$(NC)\n"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ================================
# CLEANING
# ================================

clean:
	@printf "$(RED)🧹 Deleting object files...$(NC)\n"
	rm -rf $(OBJS_DIR)

fclean: clean
	@printf "$(RED)🗑️  Deleting the executable...$(NC)\n"
	rm -f $(NAME)

# ================================
# RECOMPILATION
# ================================

re: fclean all

# ================================
# PHONY
# ================================

.PHONY: all clean fclean re
