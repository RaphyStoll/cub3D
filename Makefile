# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: blucken <blucken@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/25 15:53:09 by blucken           #+#    #+#              #
#    Updated: 2025/06/26 13:09:54 by blucken          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Program name
NAME = cub3D

# Directories
SRCDIR = src
OBJDIR = obj
INCDIR = includes
LIBFTDIR = libs/libft

# OS Detection
UNAME_S := $(shell uname -s)

# MLX Configuration
ifeq ($(UNAME_S), Darwin)
	MLXDIR = minilibx_opengl
	MLX_FLAGS = -framework OpenGL -framework AppKit
else
	MLXDIR = minilibx-linux
	MLX_FLAGS = -lXext -lX11 -lm
endif

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -g
INCLUDES = -I$(INCDIR) -I$(LIBFTDIR)/includes -I$(MLXDIR)

# Libraries
LIBFT = $(LIBFTDIR)/libft.a
MLX = $(MLXDIR)/libmlx.a

# Source files
SRCFILES = main.c \
		   init.c \
		   map_config_parser.c \
		   map_grid_parser.c \
		   map_parser.c \
		   map_validation.c \
		   parsing.c \
		   texture_loader.c \
		   textures.c \
		   time.c \
		   utils.c \
		   doors.c \
		   sprites.c \
		   utils/color_debug.c \
		   utils/debug_utils.c \
		   utils/memory_utils.c

# Object files
SRCOBJ = $(SRCFILES:%.c=$(OBJDIR)/%.o)

# Colors for pretty output
GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
YELLOW = \033[0;33m
NC = \033[0m

# Default target
all: $(NAME)

# Main target
$(NAME): $(LIBFT) $(MLX) $(SRCOBJ)
	@echo "$(BLUE)Linking $(NAME)...$(NC)"
	@$(CC) $(CFLAGS) $(SRCOBJ) -L$(LIBFTDIR) -lft -L$(MLXDIR) -lmlx $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✅ $(NAME) compiled successfully!$(NC)"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling $<...$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Build libft
$(LIBFT):
	@echo "$(BLUE)Building libft...$(NC)"
	@$(MAKE) -C $(LIBFTDIR)

# Build MLX
$(MLX):
	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR)

# Clean object files
clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	@rm -rf $(OBJDIR)
	@$(MAKE) -C $(LIBFTDIR) clean
	@$(MAKE) -C $(MLXDIR) clean

# Clean everything
fclean: clean
	@echo "$(RED)Cleaning executable and libraries...$(NC)"
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFTDIR) fclean
	@$(MAKE) -C $(MLXDIR) clean

# Rebuild everything
re: fclean all

# Additional targets
debug: CFLAGS += -DDEBUG
debug: re

# Run parser tests on all maps
parsertest: $(NAME)
	@echo "$(GREEN)Running parser tests on all maps...$(NC)"
	@chmod +x test_maps.sh
	@./test_maps.sh

# Install dependencies (for Linux)
install_deps:
ifeq ($(UNAME_S), Linux)
	@echo "$(YELLOW)Installing dependencies for Linux...$(NC)"
	@sudo apt-get update
	@sudo apt-get install gcc make xorg libxext-dev libbsd-dev
endif

# Help target
help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  all      - Build the program"
	@echo "  clean    - Remove object files"
	@echo "  fclean   - Remove object files and executable"
	@echo "  re       - Rebuild everything"
	@echo "  debug      - Build with debug flags"
	@echo "  parsertest - Run parser tests on all maps"
	@echo "  help       - Show this help"

# Declare phony targets
.PHONY: all clean fclean re debug parsertest install_deps help