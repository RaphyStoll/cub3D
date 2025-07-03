NAME_STATIC    = libft.a
NAME_DYNAMIC   = libft.so
NAME_MACOS     = libft.dylib
UNAME_S := $(shell uname -s)

SRCDIR = src
OBJDIR = obj
INCDIR = includes

CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(INCDIR)

SRC = $(wildcard $(SRCDIR)/*.c)
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Static build
all: $(NAME_STATIC)

$(NAME_STATIC): $(OBJ)
	@ar rcs $@ $^ > /dev/null 2>&1\
	&& echo "\033[32m[libft] Build succeeded!\033[0m" \
	|| echo "\033[31m[libft] Build failed!\033[0m"

# Shared object build
so:
ifeq ($(UNAME_S),Darwin)
	@$(MAKE) $(NAME_MACOS)
else
	@$(MAKE) $(NAME_DYNAMIC)
endif

$(NAME_DYNAMIC): $(SRC)
	$(CC) $(CFLAGS) -fPIC -shared $^ -o $@

$(NAME_MACOS): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -dynamiclib -o $@ $^ \
		-framework OpenGL -framework AppKit

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	@$(CC) $(CFLAGS) -c $< -o $@ > /dev/null 2>&1

clean:
	@rm -rf $(OBJDIR)
	@echo "\033[32m[libft] Clean done!\033[0m"

fclean: clean
	@rm -rf $(OBJDIR)
	@rm -f $(NAME_STATIC) $(NAME_DYNAMIC) $(NAME_MACOS)
	@echo "\033[32m[libft] Full clean done!\033[0m"

re: fclean all

.PHONY: all clean fclean re so