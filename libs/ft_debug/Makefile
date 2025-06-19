NAME = libft_debug.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDE = -I./include
SRC_DIR = src
OBJ_DIR = obj
TEST_DIR = test

SRC = $(SRC_DIR)/ft_debug.c
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
TEST_SRC = $(TEST_DIR)/main.c

all: $(NAME)

$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	rm -f test_debug

re: fclean all

test: $(NAME)
	$(CC) $(CFLAGS) $(INCLUDE) $(TEST_SRC) -L. -lft_debug -o test_debug
	./test_debug

.PHONY: all clean fclean re test
