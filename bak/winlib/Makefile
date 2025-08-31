# ------------------------------------------------------------------------------
# Couleurs
# ------------------------------------------------------------------------------

BLACK   = \033[0;30m
RED     = \033[0;91m
GREEN   = \033[0;92m
YELLOW  = \033[0;93m
BLUE    = \033[0;94m
MAGENTA = \033[0;95m
CYAN    = \033[0;96m
WHITE   = \033[0;97m
BOLD    = \033[1m
RESET   = \033[0m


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
TOTAL_OBJS := $(words $(OBJ_FILES))
PROGRESS_FILE := $(OBJ_DIR)/.progress
PROGBAR_LEN ?= 30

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
	@$(AR) $@ $^ > /dev/null 2>&1 \
		&& echo "\033[32m[winlib] Build succeeded!\033[0m" \
		|| echo "\033[31m[winlib] Build failed!\033[0m"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@count=$$(cat $(PROGRESS_FILE) 2>/dev/null || echo 0); \
	total=$(TOTAL_OBJS); [ $$total -le 0 ] && total=1; \
	[ $$count -ge $$total ] && count=0; \
	count=$$((count+1)); echo $$count > $(PROGRESS_FILE); \
	percent=$$(( (count*100)/total )); \
	bar_len=$(PROGBAR_LEN); filled=$$(( (percent*bar_len)/100 )); \
	bar=""; i=0; while [ $$i -lt $$filled ]; do bar="$$bar#"; i=$$((i+1)); done; \
	printf "\r[%-*s] %3d%% (%d/%d) Compiling: %s" $$bar_len "$$bar" $$percent $$count $$total "$<"; \
	[ $$count -eq $$total ] && printf "\n" || true

$(NAME_DYNAMIC): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(DYNAMIC_FLAGS) $^ -o $@

$(NAME_MACOS): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -dynamiclib -o $@ $^ \
		-L$(MLXDIR) -lmlx -framework OpenGL -framework AppKit


 $(MLX): 
# ifeq ($(UNAME_S), Darwin)
# 	@if [ ! -d "../../minilibx_opengl" ] || [ ! -f "../../minilibx_opengl/libmlx.a" ]; then \
# 		echo "$(BLUE)Extract mlx for macOS...$(NC)"; \
# 		tar --no-same-owner -xpf ../../minilibx_opengl.tgz -C ../..; \
# 		chmod -R 755 ../../minilibx_opengl; \
# 	fi
# else ifeq ($(UNAME_S), Linux)
# 	@if [ ! -d "../../minilibx-linux" ] || [ ! -f "../../minilibx-linux/libmlx.a" ]; then \
# 		echo "$(BLUE)Extract mlx for Linux...$(NC)"; \
# 		tar --no-same-owner -xpf ../../minilibx-linux.tgz -C ../..; \
# 		chmod -R 755 ../../minilibx-linux; \
# 	fi
# else
# 	@echo "$(YELLOW)OS not supported$(NC)"
# endif
	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR)

# ------------------------------------------------------------------------------
# Nettoyage
# ------------------------------------------------------------------------------
clean:
	@rm -rf $(OBJ_DIR)
	@echo "\033[32m[winlib] Clean done!\033[0m"

fclean: clean
	@rm -f $(NAME_STATIC) $(NAME_DYNAMIC) $(NAME_MACOS)
	@echo "\033[32m[winlib] Full clean done!\033[0m"
# ifeq ($(UNAME_S), Darwin)
# 	@echo "$(BLUE)Delet mlx for macOS...$(NC)"
# 	# rm -rf ../../minilibx_opengl
# else ifeq ($(UNAME_S), Linux)
# 	@echo "$(BLUE)Delet mlx for Linux...$(NC)"
# 	rm -rf ../../minilibx-linux
# else
# 	@echo "$(YELLOW)OS not supported$(NC)"
# endif

re: fclean all

# ------------------------------------------------------------------------------
# Phony
# ------------------------------------------------------------------------------
.PHONY: all so winliba winlibso clean fclean re