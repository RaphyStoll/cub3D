# ------------------------------------------------------------------------------
# Configuration
# ------------------------------------------------------------------------------
NAME_STATIC    = lib/winlib/winlib.a
NAME_DYNAMIC   = lib/winlib/winlib.so
NAME_MACOS     = lib/winlib/winlib.dylib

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

# ------------------------------------------------------------------------------
# Cibles principales
# ------------------------------------------------------------------------------
all: $(NAME_STATIC) $(MLX)

so: winlibso

winliba: $(NAME_STATIC) $(MLX)

winlibso:
ifeq ($(UNAME_S),Darwin)
	@$(MAKE) $(NAME_MACOS)
else
	@$(MAKE) $(NAME_DYNAMIC)
endif

# ------------------------------------------------------------------------------
# Compilation
# ------------------------------------------------------------------------------
$(NAME_STATIC): $(OBJ_FILES) $(MLX)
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
	tar -xpf ../../minilibx_opengl.tgz
else ifeq ($(UNAME_S), Linux)
	@echo "$(BLUE)Extract mlx for Linux...$(NC)"
	tar -xpf ../../minilibx-linux.tgz
else
	@echo "$(YELLOW)OS not supported$(NC)"
endif

	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR)
	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR)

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