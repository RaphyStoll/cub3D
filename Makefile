NAME = cub3D
CC = gcc
CFLAGS = -Wall -Wextra -Werror
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    PLATFORM_FLAG = -DOS_MAC
    MLX_DIR = ./minilibx_opengl
    MLX_FLAGS = -framework OpenGL -framework AppKit
else
    PLATFORM_FLAG = -DOS_LINUX
    MLX_DIR = ./minilibx-linux
    MLX_FLAGS = -lXext -lX11 -lm
endif
LIBFT_DIR = libs/libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFTSNPRINTF_DIR = libs/ft_snprintf
LIBFTSNPRINTF = $(LIBFTSNPRINTF_DIR)/libftsnprintf.a
MLX = $(MLX_DIR)/libmlx.a
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

SRCS = $(SRC_DIR)/main.c
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

HEADERS = $(INC_DIR)/cub3D.h

TEST_DIR = test
TEST_SRC = test/platform_test.c
TEST_NAME = test_cub3d

LIBFTDEBUG_DIR = libs/ft_debug
LIBFTDEBUG = $(LIBFTDEBUG_DIR)/libftdebug.a

all: $(LIBFT) $(LIBFTSNPRINTF) $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(LIBFTSNPRINTF)
	$(CC) $(CFLAGS) -o $@ $^ -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

$(TEST_NAME): $(TEST_SRC) $(LIBFT) $(LIBFTSNPRINTF) $(MLX) $(LIBFTDEBUG)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) -o $@ $< -I$(INC_DIR) -L$(LIBFTDEBUG_DIR) -lftdebug -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf -L$(MLX_DIR) -lmlx $(MLX_FLAGS)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): | $(OBJ_DIR)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(LIBFTSNPRINTF):
	$(MAKE) -C $(LIBFTSNPRINTF_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(LIBFTDEBUG):
	$(MAKE) -C $(LIBFTDEBUG_DIR)

clean:
	@rm -rf $(OBJ_DIR)
	@rm -f $(TEST_NAME)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(LIBFTSNPRINTF_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean
	$(MAKE) -C $(LIBFTDEBUG_DIR) clean

fclean: clean
	@rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(LIBFTSNPRINTF_DIR) fclean
	$(MAKE) -C $(LIBFTDEBUG_DIR) fclean

re: fclean all

platformtest: $(LIBFT) $(LIBFTSNPRINTF) $(MLX)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) -o $(TEST_NAME) $(TEST_SRC) -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf -L$(MLX_DIR) -lmlx $(MLX_FLAGS)
	./$(TEST_NAME)
	rm -f $(TEST_NAME)

.PHONY: all clean fclean re test

