# ------------------------------------------------------------------------------
# Configuration
# ------------------------------------------------------------------------------
NAME_STATIC    = player_move.a
NAME_DYNAMIC   = player_move.so
NAME_MACOS     = player_move.dylib

SRC_DIR        = .
OBJ_DIR        = objects
INC_DIR        = .
WORKFLOW       = ../..


SRC_FILES      = player_move.c
OBJ_FILES      = $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))

CC             = cc
AR             = ar rcs
CFLAGS         = -Wall -Wextra -Werror -g -I$(INC_DIR)
DYNAMIC_FLAGS  = -fPIC -shared

LIBFT = $(LIBFTDIR)/libft.a
UNAME_S := $(shell uname -s)
# ------------------------------------------------------------------------------
# Cibles principales
# ------------------------------------------------------------------------------
all: $(NAME_STATIC) 

so: winlibso

winliba: $(NAME_STATIC)

winlibso:
ifeq ($(UNAME_S),Darwin)
	@$(MAKE) $(NAME_MACOS)
else
	@$(MAKE) $(NAME_DYNAMIC)
endif

# ------------------------------------------------------------------------------
# Compilation
# ------------------------------------------------------------------------------
$(NAME_STATIC): $(OBJ_FILES)
	@mkdir -p $(dir $@)
	$(AR) $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "Compiling $< → $@"
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME_DYNAMIC): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DYNAMIC_FLAGS) $^ -o $@

$(NAME_MACOS): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -dynamiclib -o $@ $^ \
		-L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit

# ------------------------------------------------------------------------------
# Nettoyage
# ------------------------------------------------------------------------------
clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME_STATIC) $(NAME_DYNAMIC) $(NAME_MACOS)

re: fclean all

# ------------------------------------------------------------------------------
# Phony
# ------------------------------------------------------------------------------
.PHONY: all so winliba winlibso clean fclean re