NAME_STATIC = libft.a
NAME_DYNAMIC = libft.so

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
	@ar rcs $@ $^

# Shared object build
so: $(NAME_DYNAMIC)

$(NAME_DYNAMIC): $(SRC)
	$(CC) $(CFLAGS) -fPIC -shared $^ -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME_STATIC) $(NAME_DYNAMIC)

re: fclean all

.PHONY: all clean fclean re so