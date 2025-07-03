NAME = libft.a

SRCDIR = src
OBJDIR = obj
INCDIR = includes

CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(INCDIR)

SRC = $(wildcard $(SRCDIR)/*.c)
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	@ar rcs $@ $^ > /dev/null 2>&1 \
		&& echo "\033[32m[libft] Build succeeded!\033[0m" \
		|| echo "\033[31m[libft] Build failed!\033[0m"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	@$(CC) $(CFLAGS) -c $< -o $@ > /dev/null 2>&1

clean:
	@rm -rf $(OBJDIR)
	@echo "\033[32m[libft] Clean done!\033[0m"

fclean: clean
	@rm -f $(NAME)
	@echo "\033[32m[libft] Full clean done!\033[0m"

re: fclean all

.PHONY: all clean fclean re
