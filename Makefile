TESTS_DIR = ci-test
TEST_BIN_DIR = test_bin
TEST_LOG_DIR = logs
TESTS = ft_strlen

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
INC_DIR = includes

SRCS = $(SRC_DIR)/main.c
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

HEADERS = $(INC_DIR)/cub3D.h

TEST_DIR = test
TEST_SRC = test/platform_test.c
TEST_NAME = test_cub3d

all: $(LIBFT) $(LIBFTSNPRINTF) $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(LIBFTSNPRINTF)
	$(CC) $(CFLAGS) -o $@ $^ -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

$(TEST_NAME): $(TEST_SRC) $(LIBFT) $(LIBFTSNPRINTF) $(MLX)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf -L$(MLX_DIR) -lmlx $(MLX_FLAGS)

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

$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(LIBFTSNPRINTF) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

.PHONY: tests
tests: $(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))


#chaque new test ici
$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))

clean:
	@rm -rf $(OBJ_DIR)
	@rm -f $(TEST_NAME)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(LIBFTSNPRINTF_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean
	$(MAKE) clean-tests

clean-tests:
	@rm -rf $(TEST_BIN_DIR)

fclean: clean
	@rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(LIBFTSNPRINTF_DIR) fclean

re: fclean all

platformtest: $(LIBFT) $(LIBFTSNPRINTF) $(MLX)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) -o $(TEST_NAME) $(TEST_SRC) -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf -L$(MLX_DIR) -lmlx $(MLX_FLAGS)
	./$(TEST_NAME)
	rm -f $(TEST_NAME)

.PHONY: all clean fclean re test
