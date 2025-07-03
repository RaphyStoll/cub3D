# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: blucken <blucken@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/25 15:53:09 by blucken           #+#    #+#              #
#    Updated: 2025/07/03 11:06:19 by blucken          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

TESTS_DIR = ci-test
TEST_BIN_DIR = test_bin
TEST_LOG_DIR = logs
TESTS = ft_strlen win_init

NAME = cub3D

SRCDIR = src
OBJDIR = obj
INCDIR = includes
LIBFTDIR = libs/libft
WINLIBDIR = libs/winlib

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
	MLXDIR = minilibx_opengl
	MLX_FLAGS = -framework OpenGL -framework AppKit
else
	MLXDIR = minilibx-linux
	MLX_FLAGS = -lXext -lX11 -lm
endif

CC = cc
CFLAGS = -Wall -Wextra -Werror -g3
INCLUDES = -I$(INCDIR) -I$(LIBFTDIR)/includes -I$(MLXDIR)

LIBFT = $(LIBFTDIR)/libft.a
MLX = $(MLXDIR)/libmlx.a
WINLIB = $(WINLIBDIR)/winlib.a

SRCFILES = 00_init/main.c \
		   00_init/init_data.c \
		   00_init/cleanup.c \
		   00_init/cleanup_mlx.c \
		   00_init/init_doors.c \
		   00_init/init_sprites.c \
		   00_init/create_rgb.c \
		   00_init/texture_loader.c \
		   00_init/texture_manager.c \
		   00_init/time.c \
		   00_init/doors.c \
		   00_init/sprites.c \
		   01_parser/map_color_parser.c \
		   01_parser/map_texture_parser.c \
		   01_parser/map_texture_validation.c \
		   01_parser/map_wall_texture.c \
		   01_parser/map_floor_ceiling.c \
		   01_parser/map_door_sprite.c \
		   01_parser/map_identifier_parser.c \
		   01_parser/map_config_validation.c \
		   01_parser/parse_map_config.c \
		   01_parser/map_line_detection.c \
		   01_parser/map_duplicate_checker.c \
		   01_parser/map_definition_checker.c \
		   01_parser/map_file_validation.c \
		   01_parser/map_config_content_validation.c \
		   01_parser/map_character_validation.c \
		   01_parser/map_trailing_validation.c \
		   01_parser/map_grid_parser.c \
		   01_parser/map_parser.c \
		   01_parser/parsing.c \
		   01_parser/map_dimensions.c \
		   01_parser/map_line_utils.c \
		   01_parser/player_position_validation.c \
		   01_parser/flood_fill_validation.c \
		   01_parser/map_restoration.c \
		   01_parser/map_wall_validation.c \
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

$(NAME): $(MLX) $(LIBFT) $(WINLIB) $(SRCOBJ)
	@$(CC) $(CFLAGS) $(SRCOBJ) -L$(LIBFTDIR) -lft -L$(MLXDIR) -lmlx $(MLX_FLAGS) -o $(NAME) > /dev/null 2>&1 \
		&& echo "\033[32m[cub3D] Build succeeded!\033[0m" \
		|| echo "\033[31m[cub3D] Build failed!\033[0m"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@ > /dev/null 2>&1

$(LIBFT):
	@$(MAKE) -C $(LIBFTDIR) > /dev/null 2>&1 \
		&& echo "\033[32m[libft] Build succeeded!\033[0m" \
		|| echo "\033[31m[libft] Build failed!\033[0m"

$(WINLIB): $(MLX)
	@$(MAKE) -C $(WINLIBDIR) > /dev/null 2>&1 \
		&& echo "\033[32m[winlib] Build succeeded!\033[0m" \
		|| echo "\033[31m[winlib] Build failed!\033[0m"

$(MLX):
ifeq ($(UNAME_S), Darwin)
	@if [ ! -d "minilibx_opengl" ] || [ ! -f "minilibx_opengl/libmlx.a" ]; then \
		tar --no-same-owner -xpf minilibx_opengl.tgz > /dev/null 2>&1; \
		mv minilibx_opengl_* minilibx_opengl > /dev/null 2>&1; \
	fi
else ifeq ($(UNAME_S), Linux)
	@if [ ! -d "minilibx-linux" ] || [ ! -f "minilibx-linux/libmlx.a" ]; then \
		tar --no-same-owner -xpf minilibx-linux.tgz > /dev/null 2>&1; \
	fi
else
	@echo "OS not supported"
endif
	@$(MAKE) -C $(MLXDIR) > /dev/null 2>&1 \
		&& echo "\033[32m[mlx] Build succeeded!\033[0m" \
		|| echo "\033[31m[mlx] Build failed!\033[0m"

$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(WINLIB) $(MLX) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INCDIR) -L$(LIBFTDIR) -lft -L$(WINLIBDIR) libs/winlib/winlib.a -L$(MLXDIR) -lmlx $(MLX_FLAGS)

ci-test: \
$(LIBFT) $(MLX) \
$(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))

$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))


clean:
	@rm -rf $(OBJDIR)
	@$(MAKE) -C $(LIBFTDIR) clean > /dev/null 2>&1
	@$(MAKE) -C $(WINLIBDIR) clean > /dev/null 2>&1
	@$(MAKE) -C $(MLXDIR) clean > /dev/null 2>&1
	@echo "\033[32m[cub3D] Clean done!\033[0m"

clean-tests:
	@rm -rf $(TEST_BIN_DIR)

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFTDIR) fclean > /dev/null 2>&1
	@$(MAKE) -C $(WINLIBDIR) fclean > /dev/null 2>&1
	@$(MAKE) -C $(MLXDIR) clean > /dev/null 2>&1
	@echo "\033[32m[cub3D] Full clean done!\033[0m"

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

IMAGE_NAME = cub3d-linux
CONTAINER_NAME = cub3d_container

docker_build:
	@echo "$(YELLOW)🔨 Building Docker image '$(IMAGE_NAME)'...$(NC)"
	docker build -t $(IMAGE_NAME) .

docker_run:
	@echo "$(YELLOW)🚀 Running container from image '$(IMAGE_NAME)'...$(NC)"
	docker run -it --rm --name $(CONTAINER_NAME) -v "$(shell pwd)":/app $(IMAGE_NAME)

help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  all      - Build the program"
	@echo "  clean    - Remove object files"
	@echo "  fclean   - Remove object files and executable"
	@echo "  re       - Rebuild everything"
	@echo "  debug      - Build with debug flags"
	@echo "  parsertest - Run parser tests on all maps"
	@echo "  help       - Show this help"

.PHONY: all clean fclean re debug parsertest install_deps help ci-test