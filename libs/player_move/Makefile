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
openal-soft-include ?= ../../libs/audio/openal-soft/include
CFLAGS         = -Wall -Wextra -Werror -g -I$(INC_DIR) -I$(openal-soft-include)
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
	@echo "$(YELLOW)Compiling $< → $@ $(RESET)"
	@$(AR) $@ $^
	

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling $< → $@ $(RESET)"
	@$(CC) $(CFLAGS) -c $< -o $@ > /dev/null 2>&1 \
	&& echo "\033[32mBuild succeeded!\033[0m" \
	|| echo "\033[31mBuild failed!\033[0m"

$(NAME_DYNAMIC): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling $< → $@ $(RESET)"
	@$(CC) $(CFLAGS) $(DYNAMIC_FLAGS) $^ -o $@ > /dev/null 2>&1 \
	&& echo "\033[32mBuild succeeded!\033[0m" \
	|| echo "\033[31mBuild failed!\033[0m"

$(NAME_MACOS): $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling $< → $@ $(RESET)"
	@$(CC) $(CFLAGS) -dynamiclib -o $@ $^ \
		-L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit > /dev/null 2>&1\
	&& echo "\033[32mBuild succeeded!\033[0m" \
	|| echo "\033[31mBuild failed!\033[0m"

# ------------------------------------------------------------------------------
# Nettoyage
# ------------------------------------------------------------------------------
clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(BLUE) [player_move lib] Cleaning...$(RESET)"
	@rm -f $(NAME_STATIC) $(NAME_DYNAMIC) $(NAME_MACOS) > /dev/null 2>&1
	@echo "$(RED) [player_move lib] Clean done!$(RESET)"

re: fclean all

# ------------------------------------------------------------------------------
# Phony
# ------------------------------------------------------------------------------
.PHONY: all so winliba winlibso clean fclean re