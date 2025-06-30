# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: blucken <blucken@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/25 15:53:09 by blucken           #+#    #+#              #
#    Updated: 2025/06/30 14:37:20 by blucken          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

TESTS_DIR = ci-test
TEST_BIN_DIR = test_bin
TEST_LOG_DIR = logs
TESTS = ft_strlen

NAME = cub3D

SRCDIR = src
OBJDIR = obj
INCDIR = includes
LIBFTDIR = libs/libft

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
	MLXDIR = minilibx_opengl
	MLX_FLAGS = -framework OpenGL -framework AppKit
else
	MLXDIR = minilibx-linux
	MLX_FLAGS = -lXext -lX11 -lm
endif

CC = cc
CFLAGS = -Wall -Wextra -Werror -g
INCLUDES = -I$(INCDIR) -I$(LIBFTDIR)/includes -I$(MLXDIR)

LIBFT = $(LIBFTDIR)/libft.a
MLX = $(MLXDIR)/libmlx.a

SRCFILES = main.c \
		   init_data.c \
		   cleanup.c \
		   cleanup_mlx.c \
		   init_doors.c \
		   init_sprites.c \
		   create_rgb.c \
		   map_color_parser.c \
		   map_texture_parser.c \
		   map_texture_validation.c \
		   map_wall_texture.c \
		   map_floor_ceiling.c \
		   map_door_sprite.c \
		   map_identifier_parser.c \
		   map_config_validation.c \
		   parse_map_config.c \
		   map_line_detection.c \
		   map_duplicate_checker.c \
		   map_definition_checker.c \
		   map_file_validation.c \
		   map_config_content_validation.c \
		   map_character_validation.c \
		   map_trailing_validation.c \
		   map_grid_parser.c \
		   map_parser.c \
		   parsing.c \
		   map_dimensions.c \
		   map_line_utils.c \
		   texture_loader.c \
		   texture_manager.c \
		   time.c \
		   doors.c \
		   sprites.c \
		   player_position_validation.c \
		   flood_fill_validation.c \
		   map_restoration.c \
		   map_wall_validation.c \
		   utils/alloc_check.c \
		   utils/array_cleanup.c \
		   utils/array_memory.c \
		   utils/color_debug.c \
		   utils/debug_utils.c \
		   utils/memory_cleanup.c \
		   utils/safe_memory.c \
		   utils/is_empty_line.c


SRCOBJ = $(SRCFILES:%.c=$(OBJDIR)/%.o)

GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
YELLOW = \033[0;33m
NC = \033[0m

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(SRCOBJ)
	@echo "$(BLUE)Linking $(NAME)...$(NC)"
	@$(CC) $(CFLAGS) $(SRCOBJ) -L$(LIBFTDIR) -lft -L$(MLXDIR) -lmlx $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✅ $(NAME) compiled successfully!$(NC)"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling $<...$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	@echo "$(BLUE)Building libft...$(NC)"
	@$(MAKE) -C $(LIBFTDIR)

$(MLX):
	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR)

$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(LIBFTSNPRINTF) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

.PHONY: ci-test
ci-test: $(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))


#chaque new test ici
$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))

$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(LIBFTSNPRINTF) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

.PHONY: ci-test
ci-test: $(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))


#chaque new test ici
$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))

$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(LIBFTSNPRINTF) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

.PHONY: ci-test
ci-test: $(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))


#chaque new test ici
$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))

clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	@rm -rf $(OBJDIR)
	@$(MAKE) -C $(LIBFTDIR) clean
	@$(MAKE) -C $(MLXDIR) clean
		$(MAKE) clean-tests

clean-tests:
	@rm -rf $(TEST_BIN_DIR)

fclean: clean
	@echo "$(RED)Cleaning executable and libraries...$(NC)"
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFTDIR) fclean
	@$(MAKE) -C $(MLXDIR) clean

doc:
	@echo "\033[33mGenerating documentation...\033[0m"
	@doxygen doc/Doxyfile

re: fclean all

debug: CFLAGS += -DDEBUG
debug: re

parsertest: $(NAME)
	@echo "$(GREEN)Running parser tests on all maps...$(NC)"
	@chmod +x test_maps.sh
	@./test_maps.sh

install_deps:
ifeq ($(UNAME_S), Linux)
	@echo "$(YELLOW)Installing dependencies for Linux...$(NC)"
	@sudo apt-get update
	@sudo apt-get install gcc make xorg libxext-dev libbsd-dev
endif

help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  all      - Build the program"
	@echo "  clean    - Remove object files"
	@echo "  fclean   - Remove object files and executable"
	@echo "  re       - Rebuild everything"
	@echo "  debug      - Build with debug flags"
	@echo "  parsertest - Run parser tests on all maps"
	@echo "  help       - Show this help"

.PHONY: all clean fclean re debug parsertest install_deps help