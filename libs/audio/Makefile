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
NAME_STATIC    = audiolib.a
NAME_DYNAMIC   = audiolib.so
NAME_MACOS     = audiolib.dylib

SRC_DIR        = .
OBJ_DIR        = objects
INC_DIR        = .
WORKFLOW       = ../..

SRC_FILES      =	audio_buffers.c \
					audio_cleanup.c \
					audio_init.c \
					audio_playback.c \
					audio_sources.c \
					utils/audio_get_error_string.c \
					utils/buffer_storage.c \
					utils/buffer_utils.c \
					utils/file_utils.c \
					utils/max_buffer_setup.c \
					utils/max_sources_setup.c \
					utils/wav_utils.c \
					utils/buffer_create_and_populate.c \
					utils/buffer_find_free_slot.c \
					utils/debug_dump_pcm16.c \
					utils/cleanup_buffer_data.c \
					utils/create_openal_buffer.c \
					dr_wave/dr_wav_wrapper.c \
					dr_wave/analysis/dr_wav_file_analyser.c \
					dr_wave/analysis/dr_wav_checker.c \
					dr_wave/analysis/drwav_print_analyser.c \
					dr_wave/analysis/dr_wav_analyser.c \
					dr_wave/analysis/check_audio_quality.c \
					dr_wave/analysis/check_bit_depth.c \
					dr_wave/analysis/check_channels.c \
					dr_wave/analysis/check_duration.c \
					dr_wave/analysis/check_file_size.c \
					dr_wave/analysis/analysis_free.c \
					dr_wave/analysis/utils/print_double_line_0dec.c \
					dr_wave/analysis/utils/print_double_line_2dec.c \
					audio_sources_stop.c


OBJ_FILES      = $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))
TOTAL_OBJS := $(words $(OBJ_FILES))
PROGRESS_FILE := $(OBJ_DIR)/.progress
PROGBAR_LEN ?= 30

CC             = cc
AR             = ar rcs
CFLAGS         = -Wall -Wextra -Werror -g -I$(INC_DIR) -I$(LIBFTDIR)/includes -I../../includes -Idr_wave $(OPENAL_DEFINES) -DDRWAV_ENABLE_ANALYZER=$(DRWAV_ENABLE_ANALYZER)
DYNAMIC_FLAGS  = -fPIC -shared

# OpenAL Soft configuration (static linking - self-contained)
OPENAL_SOFT_DIR = openal-soft
OPENAL_SOFT_INC = $(OPENAL_SOFT_DIR)/include
OPENAL_SOFT_LIB = $(OPENAL_SOFT_DIR)/libopenal.a

# Platform-specific OpenAL configuration
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	OPENAL_FLAGS = $(OPENAL_SOFT_LIB) -framework CoreAudio -framework AudioToolbox -framework CoreFoundation
	OPENAL_INCLUDES = -I$(OPENAL_SOFT_INC)
	OPENAL_DEFINES = 
	OPENAL_DEPS = $(OPENAL_SOFT_LIB)
else
	OPENAL_SOFT_LIB = $(OPENAL_SOFT_DIR)/libopenal.a
	OPENAL_FLAGS = $(OPENAL_SOFT_LIB) -lpthread -lm -ldl
	OPENAL_INCLUDES = -I$(OPENAL_SOFT_INC)
	OPENAL_DEFINES = 
	OPENAL_DEPS = $(OPENAL_SOFT_LIB)
endif

LIBFT = $(LIBFTDIR)/libft.a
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

$(OPENAL_SOFT_LIB):
	@echo "$(CYAN)Building OpenAL Soft static library for $(UNAME_S)...$(RESET)"
	@if [ ! -f "$(OPENAL_SOFT_DIR)/CMakeLists.txt" ]; then \
		echo "$(RED)Error: OpenAL Soft sources not found. Run: git submodule update --init$(RESET)"; \
		exit 1; \
	fi
	@./build_openal.sh
	@if [ ! -f "$(OPENAL_SOFT_LIB)" ]; then \
		echo "$(RED)Error: Failed to build OpenAL Soft static library$(RESET)"; \
		exit 1; \
	fi
	@echo "$(GREEN)OpenAL Soft static library built successfully!$(RESET)"

$(NAME_STATIC): $(OPENAL_DEPS) $(OBJ_FILES)
	@mkdir -p $(dir $@)
	@$(AR) $@ $(OBJ_FILES) > /dev/null 2>&1 \
		&& echo "\033[32m[audiolib] Build succeeded!\033[0m" \
		|| echo "\033[31m[audiolib] Build failed!\033[0m"
	

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(OPENAL_INCLUDES) -c $< -o $@
	@count=$$(cat $(PROGRESS_FILE) 2>/dev/null || echo 0); \
	total=$(TOTAL_OBJS); [ $$total -le 0 ] && total=1; \
	[ $$count -ge $$total ] && count=0; \
	count=$$((count+1)); echo $$count > $(PROGRESS_FILE); \
	percent=$$(( (count*100)/total )); \
	bar_len=$(PROGBAR_LEN); filled=$$(( (percent*bar_len)/100 )); \
	bar=""; i=0; while [ $$i -lt $$filled ]; do bar="$$bar#"; i=$$((i+1)); done; \
	printf "\r[%-*s] %3d%% (%d/%d) Compiling: %s" $$bar_len "$$bar" $$percent $$count $$total "$<"; \
	[ $$count -eq $$total ] && printf "\n" || true

$(NAME_DYNAMIC): $(OPENAL_DEPS) $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(DYNAMIC_FLAGS) $(addprefix $(SRC_DIR)/, $(SRC_FILES)) -o $@ $(OPENAL_FLAGS) > /dev/null 2>&1 \
	&& echo "\033[32mBuild succeeded!\033[0m" \
	|| echo "\033[31mBuild failed!\033[0m"

$(NAME_MACOS): $(OPENAL_DEPS) $(addprefix $(SRC_DIR)/, $(SRC_FILES))
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -dynamiclib -o $@ $(addprefix $(SRC_DIR)/, $(SRC_FILES)) $(OPENAL_FLAGS) > /dev/null 2>&1\
	&& echo "\033[32mBuild succeeded!\033[0m" \
	|| echo "\033[31mBuild failed!\033[0m"

# ------------------------------------------------------------------------------
# Nettoyage
# ------------------------------------------------------------------------------
clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(BLUE) [audio lib] Cleaning...$(RESET)"
	@rm -f $(NAME_STATIC) $(NAME_DYNAMIC) $(NAME_MACOS) > /dev/null 2>&1
<<<<<<< HEAD
	#@rm -rf $(OPENAL_SOFT_DIR)/build $(OPENAL_SOFT_LIB) > /dev/null 2>&1
=======
#	@rm -rf $(OPENAL_SOFT_DIR)/build $(OPENAL_SOFT_LIB) > /dev/null 2>&1
>>>>>>> main
	@echo "$(RED) [audio lib] Clean done!$(RESET)"

re: fclean all

# ------------------------------------------------------------------------------
# Tests
# ------------------------------------------------------------------------------
drwav_tester: $(NAME_STATIC)
	@echo "$(CYAN)Building dr_wav comprehensive tester...$(RESET)"
	@$(CC) $(CFLAGS) -o ../../test/drwav_tester \
		../../test/test_drwav_comprehensive.c \
		$(NAME_STATIC) \
		../../libs/libft/libft.a \
		$(OPENAL_FLAGS) \
		-lm
	@echo "$(GREEN)dr_wav tester built successfully!$(RESET)"
	@echo "$(YELLOW)Running dr_wav tests...$(RESET)"
	@cd ../../test && ./drwav_tester
	@echo "$(CYAN)dr_wav testing completed!$(RESET)"

# ------------------------------------------------------------------------------
# Phony
# ------------------------------------------------------------------------------
.PHONY: all so winliba winlibso clean fclean re openal-soft-build openal-soft-clean drwav_tester

# Additional targets
openal-soft-build: $(OPENAL_SOFT_LIB)

openal-soft-clean:
	@echo "$(BLUE)Cleaning OpenAL Soft...$(RESET)"
	@rm -rf $(OPENAL_SOFT_DIR)/build $(OPENAL_SOFT_LIB)
	@echo "$(RED)OpenAL Soft cleaned!$(RESET)"