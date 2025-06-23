NAME = libparser.a
CC = gcc
CFLAGS = -Wall -Wextra -Werror
AR = ar
ARFLAGS = rcs

SRC_DIR = .
OBJ_DIR = obj
INC_DIR = ../../includes
LIBS_DIR = ../../libs

LIBFT_DIR = $(LIBS_DIR)/libft
LIBFT_INC = $(LIBFT_DIR)
LIBFT = $(LIBFT_DIR)/libft.a

LIBFTSNPRINTF_DIR = $(LIBS_DIR)/ft_snprintf
LIBFTSNPRINTF_INC = $(LIBFTSNPRINTF_DIR)/include
LIBFTSNPRINTF = $(LIBFTSNPRINTF_DIR)/libftsnprintf.a

LIBFTDEBUG_DIR = $(LIBS_DIR)/ft_debug
LIBFTDEBUG_INC = $(LIBFTDEBUG_DIR)/include
LIBFTDEBUG = $(LIBFTDEBUG_DIR)/libftdebug.a

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    PLATFORM_FLAG = -DOS_MAC
else
    PLATFORM_FLAG = -DOS_LINUX
endif

INCLUDES = -I$(INC_DIR) -I$(LIBFT_INC) -I$(LIBFTSNPRINTF_INC) -I$(LIBFTDEBUG_INC)

SRCS = $(filter-out $(SRC_DIR)/test.c, $(wildcard $(SRC_DIR)/*.c))
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

TEST_SRC = $(SRC_DIR)/test.c
TEST_OBJ = $(OBJ_DIR)/test.o
TEST_NAME = test_parser

all: $(NAME)

$(NAME): $(LIBFT) $(LIBFTSNPRINTF) $(LIBFTDEBUG) $(OBJS)
	$(AR) $(ARFLAGS) $@ $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) $(INCLUDES) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

test: $(NAME) $(TEST_OBJ) $(LIBFT) $(LIBFTSNPRINTF) $(LIBFTDEBUG)
	$(CC) $(CFLAGS) $(PLATFORM_FLAG) $(INCLUDES) $(TEST_OBJ) -o $(TEST_NAME) -L. -lparser -L$(LIBFTDEBUG_DIR) -lftdebug -L$(LIBFTSNPRINTF_DIR) -lftsnprintf -L$(LIBFT_DIR) -lft

$(LIBFT):
	@make -C $(LIBFT_DIR)

$(LIBFTSNPRINTF):
	@make -C $(LIBFTSNPRINTF_DIR)

$(LIBFTDEBUG):
	@make -C $(LIBFTDEBUG_DIR)

clean:
	@rm -rf $(OBJ_DIR)
	@rm -f $(TEST_NAME)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re test
