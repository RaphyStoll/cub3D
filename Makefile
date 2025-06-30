TESTS_DIR = ci-test
TEST_BIN_DIR = test_bin
TEST_LOG_DIR = logs
TESTS = ft_strlen

NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar rcs
DYNAMIC_LIB = -fPIC -shared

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


LIBDIR = libs
LIBFT_DIR = libs/libft
LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a
WINLIB_DIR = $(LIBDIR)/winlib
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = includes

SRCS = $(SRC_DIR)/main.c
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

HEADERS = $(INC_DIR)/cub3D.h

TEST_DIR = test
TEST_SRC = test/platform_test.c
TEST_NAME = test_cub3d

LIBFTDEBUG_DIR = libs/ft_debug
LIBFTDEBUG = $(LIBFTDEBUG_DIR)/libftdebug.a

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

INCLUDES = -Iincludes

winliba: libs/winlib/winlib.a

libs/winlib/winlib.a: $(WINLIB_DIR)/open_win.o
	ar rcs $@ $^

$(WINLIB_DIR)/open_win.o: $(WINLIB_DIR)/open_win.c
	$(CC) $(CFLAGS) -I$(INC_DIR) -I$(MLX_DIR) -c $< -o $@

ifeq ($(UNAME_S),Darwin)
winlibso: libs/winlib/winlib.dylib

libs/winlib/winlib.dylib: $(WINLIB_DIR)/open_win.c
	$(CC) $(CFLAGS) -dynamiclib -o $@ $< -I$(INC_DIR) -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
endif

ifeq ($(UNAME_S),Linux)
winlibso: libs/winlib/winlib.so

libs/winlib/winlib.so: $(WINLIB_DIR)/open_win.c
	$(CC) $(CFLAGS) $(DYNAMIC_LIB) -o $@ $< -I$(INC_DIR) -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
endif

all: $(LIBFT) $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -o $@ $^ -I$(INC_DIR) -L$(LIBFT_DIR) 

$(TEST_NAME): $(TEST_SRC) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -L$(MLX_DIR) -lmlx $(MLX_FLAGS)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): | $(OBJ_DIR)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(LIBFTSNPRINTF) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INC_DIR) -L$(LIBFT_DIR) -lft -L$(LIBFTSNPRINTF_DIR) -lftsnprintf

.PHONY: ci-test
ci-test: $(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))

	



#chaque new test ici
$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))


clean:
	@rm -rf $(OBJ_DIR)
	@rm -f $(TEST_NAME)
	$(MAKE) -C $(MLX_DIR) clean
	$(MAKE) clean-tests

clean-tests:
	@rm -rf $(TEST_BIN_DIR)

fclean: clean
	@rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

platformtest: $(LIBFT) $(LIBFTSNPRINTF) $(MLX)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) -o $(TEST_NAME) $(TEST_SRC) -I$(INC_DIR) -L$(LIBFT_DIR) -L$(MLX_DIR) -lmlx $(MLX_FLAGS)
	./$(TEST_NAME)
	rm -f $(TEST_NAME)

.PHONY: all clean fclean re test
