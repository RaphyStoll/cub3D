# ------------------------------------------------------------------------------
# Configuration
# ------------------------------------------------------------------------------
NAME_STATIC    = winlib.a
NAME_DYNAMIC   = winlib.so
NAME_MACOS     = winlib.dylib

SRC_DIR        = .
OBJ_DIR        = objects
INC_DIR        = .
WORKFLOW       = ../..


SRC_FILES      = open_win.c win_utils.c
OBJ_FILES      = $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))

CC             = cc
AR             = ar rcs
CFLAGS         = -Wall -Wextra -Werror -g -I$(INC_DIR)
DYNAMIC_FLAGS  = -fPIC -shared

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
	MLXDIR = ../../minilibx_opengl
	MLX_FLAGS = -framework OpenGL -framework AppKit
else
	MLXDIR = ../../minilibx-linux
	MLX_FLAGS = -lXext -lX11 -lm
endif

MLX = $(MLXDIR)/libmlx.a
LIBFT = $(LIBFTDIR)/libft.a

# ------------------------------------------------------------------------------
# Cibles principales
# ------------------------------------------------------------------------------
all: $(MLX) $(NAME_STATIC) 

so: $(MLX) winlibso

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


$(MLX): 
ifeq ($(UNAME_S), Darwin)
	@echo "$(BLUE)Extract mlx for macOS...$(NC)"
	@tar --no-same-owner -xpf ../../minilibx_opengl.tgz -C ../..
	@chmod -R 755 ../../minilibx_opengl
else ifeq ($(UNAME_S), Linux)
	@echo "$(BLUE)Extract mlx for Linux...$(NC)"
	@tar --no-same-owner -xpf ../../minilibx-linux.tgz -C ../..
	@chmod -R 755 ../../minilibx-linux
else
	@echo "$(YELLOW)OS not supported$(NC)"
endif
	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR)

# ------------------------------------------------------------------------------
# Nettoyage
# ------------------------------------------------------------------------------
clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME_STATIC) $(NAME_DYNAMIC) $(NAME_MACOS)
ifeq ($(UNAME_S), Darwin)
	@echo "$(BLUE)Delet mlx for macOS...$(NC)"
	rm -rf ../../minilibx_opengl
else ifeq ($(UNAME_S), Linux)
	@echo "$(BLUE)Delet mlx for Linux...$(NC)"
	rm -rf ../../minilibx-linux
else
	@echo "$(YELLOW)OS not supported$(NC)"
endif

re: fclean all

# ------------------------------------------------------------------------------
# Phony
# ------------------------------------------------------------------------------
.PHONY: all so winliba winlibso clean fclean re