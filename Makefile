
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/25 15:53:09 by blucken           #+#    #+#              #
#    Updated: 2025/09/13 21:04:22 by raphaelferr      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

TESTS_DIR = ci-test
TEST_BIN_DIR = test_bin
TEST_LOG_DIR = logs
TESTS = ft_strlen win_init

NAME = cub3D

SRCDIR = src
OBJDIR = obj
INCDIR = includes
LIBFTDIR = libs/libft
PLAYER_MOVEDIR = libs/player_move
AUDIODIR = libs/audio


UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
	MLXDIR = minilibx_opengl
	MLX_FLAGS = -framework OpenGL -framework AppKit
else
	MLXDIR = minilibx-linux
	MLX_FLAGS = -lXext -lX11 -lm
endif

CC = cc

ifeq ($(UNAME_S), Darwin)
	CFLAGS = -Werror -Wextra -Wall -O3 -g -fno-signed-zeros -freciprocal-math -ffp-contract=fast -Xclang -menable-no-nans -Xclang -menable-no-infs -Wunused-function -Wunused-member-function
	LDFLAGS_NOWARN ?= -Wl,-w
else
	CFLAGS = -Werror -Wextra -Wall -O3 -g3 -fno-signed-zeros -freciprocal-math -ffp-contract=fast -Wno-error=unused-result -Wunused-function -Wunused-function
	LDFLAGS_NOWARN ?=
endif

INCLUDES = -I$(INCDIR) -I$(LIBFTDIR)/includes -I$(MLXDIR) -I$(AUDIODIR) -I$(AUDIODIR)/openal-soft/include

LIBFT = $(LIBFTDIR)/libft.a
MLX = $(MLXDIR)/libmlx.a
PLAYER_MOVE = $(PLAYER_MOVEDIR)/player_move.a
AUDIOLIB = $(AUDIODIR)/audiolib.a

ifeq ($(UNAME_S), Darwin)
	AUDIO_DEPS = $(AUDIODIR)/openal-soft/libopenal.a
	AUDIO_LINKFLAGS = $(AUDIODIR)/openal-soft/libopenal.a -framework CoreAudio -framework AudioToolbox -framework CoreFoundation -lc++
else
	AUDIO_DEPS = $(AUDIODIR)/openal-soft/libopenal.a
	AUDIO_LINKFLAGS = $(AUDIODIR)/openal-soft/libopenal.a -lpthread -lm -ldl -lstdc++
endif


ALLLIBS = $(LIBFT) $(MLX) $(PLAYER_MOVE) $(AUDIOLIB)
LINKFLAGS = -L$(LIBFTDIR) -lft -L$(MLXDIR) -lmlx $(MLX_FLAGS) \
			-L$(PLAYER_MOVEDIR) -L$(AUDIODIR) $(AUDIO_LINKFLAGS)

SRCFILES = 00_init/main.c \
		   00_init/init_data.c \
		   00_init/cleanup.c \
		   00_init/cleanup_map.c \
		   00_init/change_map.c \
		   00_init/handle_key_select.c \
		   00_init/cleanup_menu.c \
		   00_init/cleanup_aa.c \
		   00_init/cleanup_ray.c \
		   00_init/cleanup_mlx.c \
		   00_init/cleanup_audio.c \
		   00_init/minimap_init.c \
		   00_init/init_doors.c \
		   00_init/init_sprites.c \
		   00_init/init_audio.c \
		   00_init/sound_loader.c \
		   00_init/sound_loader_helper.c \
		   00_init/create_rgb.c \
		   00_init/texture_loader.c \
		   00_init/texture_manager.c \
		   00_init/init_enemies.c \
		   00_init/time.c \
		   00_init/init_dda.c \
		   00_init/init_ray.c \
		   00_init/init_aa.c \
		   00_init/doors.c \
		   00_init/aa_switch.c \
		   00_init/sprites.c \
		   00_init/key_render.c \
		   00_init/handle_config_key.c \
		   00_init/mouse_input.c \
		   00_init/exit_handler.c \
		   00_init/handle_key.c \
		   00_init/handle_key_release.c \
		   00_init/increment_current_aa.c \
		   00_init/increment_intensity.c \
		   00_init/handle_key_menu.c \
		   00_init/mouse_hide.c \
		   00_init/mouse_to_center.c \
		   00_init/select_menu.c \
		   00_init/handle_key_option_menu.c \
		   00_init/valid_menu_choice.c \
		   00_init/sound_loader_foodsteps.c \
		   01_parser/load_cub_file.c \
		   01_parser/sound_parser.c \
		   01_parser/extract_sound_data.c \
		   01_parser/map_color_parser.c \
		   01_parser/map_texture_parser.c \
		   01_parser/map_texture_validation.c \
		   01_parser/map_wall_texture.c \
		   01_parser/map_floor_ceiling.c \
		   01_parser/map_door_sprite.c \
		   01_parser/map_identifier_parser.c \
		   01_parser/map_config_validation.c \
		   01_parser/parse_map_config.c \
		   01_parser/map_line_detection.c \
		   01_parser/map_duplicate_checker.c \
		   01_parser/map_definition_checker.c \
		   01_parser/map_file_validation.c \
		   01_parser/map_config_content_validation.c \
		   01_parser/map_character_validation.c \
		   01_parser/map_grid_parser.c \
		   01_parser/map_parser.c \
		   01_parser/map_parser_2.c \
		   01_parser/map_border_valid.c \
		   01_parser/player_init.c \
		   01_parser/skip_line_config.c \
		   01_parser/map_line_counter.c \
		   01_parser/validate_no_content_after_map.c \
		   01_parser/map_content_load.c \
		   01_parser/map_line_utils.c \
		   01_parser/player_position_validation.c \
		   01_parser/flood_fill_validation.c \
		   01_parser/flood_fill_utils.c \
		   01_parser/map_restoration.c \
		   01_parser/map_wall_validation.c \
		   utils/alloc_check.c \
		   utils/array_cleanup.c \
		   utils/array_memory.c \
		   utils/color_debug.c \
		   utils/debug_utils.c \
		   utils/memory_cleanup.c \
		   utils/safe_memory.c \
		   utils/is_empty_line.c \
		   utils/pixel_utils.c \
		   utils/draw_shapes.c \
		   utils/draw_text.c \
		   utils/draw_menu_text.c \
		   utils/get_alpha.c \
		   utils/print_map_debug.c  \
		   utils/check_color_validity.c \
		   utils/compute_poly3.c \
		   utils/check_momory.c \
		   03_game_engine/audio/sound_one_shot.c \
		   03_game_engine/audio/sound_play_loop.c \
		   03_game_engine/audio/sound_stop.c \
		   03_game_engine/audio/sound_play_count_start.c \
		   03_game_engine/audio/sound_play_count_update.c \
		   03_game_engine/audio/sound_play_count_stop.c \
		   03_game_engine/audio/sound_play_bpm.c \
		   03_game_engine/audio/sound_play_footstep.c \
		   03_game_engine/render_3d.c \
		   03_game_engine/tab_menu/draw_all_background.c \
		   03_game_engine/tab_menu/draw_tab_options.c\
		   03_game_engine/tab_menu/draw_shortcut.c\
		   03_game_engine/raycasting/setup_ray.c \
		   03_game_engine/raycasting/perform_dda.c \
		   03_game_engine/raycasting/threads_render/render_walls_mt.c \
		   03_game_engine/raycasting/threads_render/threads_prepare.c \
		   03_game_engine/mirror/mirror_reflection.c \
		   03_game_engine/mirror/debug_mirror.c \
		   utils/shade_utils.c \
		   utils/textures_utils.c \
		   utils/textures_utils_2.c \
		   utils/fast_sqrt.c \
		   03_game_engine/camera/oscillation.c \
		   03_game_engine/camera/camera_move.c \
		   03_game_engine/raycasting/compute_line_height.c \
		   03_game_engine/raycasting/compute_draw_limits.c \
		   03_game_engine/raycasting/compute_perp_dist.c \
		   03_game_engine/raycasting/dda_checks.c \
		   03_game_engine/player/move_player.c \
		   03_game_engine/player/apply_movement.c \
		   03_game_engine/player/player_move_backward.c \
		   03_game_engine/player/player_move_forward.c \
		   03_game_engine/player/player_collision.c \
		   03_game_engine/player/player_collision_helper.c \
		   03_game_engine/player/player_debug.c \
		   03_game_engine/player/player_rotation.c \
		   03_game_engine/player/player_strafe.c \
		   03_game_engine/player/player_strafe_helper.c \
		   03_game_engine/floor_ceiling/draw_ceiling_color.c \
		   03_game_engine/floor_ceiling/draw_ceiling_texture.c \
		   03_game_engine/floor_ceiling/draw_floor_and_ceiling.c \
		   03_game_engine/floor_ceiling/draw_floor_color.c \
		   03_game_engine/floor_ceiling/draw_floor_texture.c \
		   03_game_engine/minimap/clear_minimap.c \
		   03_game_engine/minimap/draw_minimap.c \
		   03_game_engine/minimap/draw_player_marker.c \
		   03_game_engine/minimap/draw_rotated_cell.c \
		   03_game_engine/minimap/apply_minimap_fade.c \
		   03_game_engine/minimap/merge_minimap_to_main_image.c \
		   03_game_engine/minimap/is_valid_map_pos.c \
		   03_game_engine/minimap/fill_rotated_cell.c \
		   03_game_engine/minimap/utils/rotate_point.c \
		   03_game_engine/minimap/utils/calculate_rotated_corners.c \
		   03_game_engine/minimap/utils/is_point_inside_rect.c \
		   03_game_engine/minimap/utils/calculate_pixel_opacity.c \
		   03_game_engine/blur_effect/blur_main.c \
		   03_game_engine/blur_effect/blur_init.c \
		   03_game_engine/blur_effect/blur_filter_utils.c \
		   03_game_engine/blur_effect/blur_filter_create.c \
		   03_game_engine/blur_effect/blur_merge.c \
		   03_game_engine/blur_effect/blur_simd.c \
		   03_game_engine/blur_effect/blur_cache.c \
		   03_game_engine/blur_effect/blur_alloc_img.c \
		   03_game_engine/blur_effect/blur_filter_pixel.c \
		   03_game_engine/blur_effect/blur_lookup_utils.c \
		   03_game_engine/sprites/sprite_manager.c \
		   03_game_engine/sprites/sprite_drawer.c \
		   03_game_engine/sprites/sprite_drawer_helper.c \
		   03_game_engine/sprites/sprite_processor.c \
		   03_game_engine/sprites/sprite_renderer.c \
		   03_game_engine/sprites/sprite_position_calculator.c \
		   03_game_engine/sprites/sprite_texture_manager.c \
		   03_game_engine/sprites/sprite_pixel_drawer.c \
		   03_game_engine/ennemies/enemy_manager.c \
		   03_game_engine/ennemies/enemy_drawer.c \
		   03_game_engine/ennemies/enemy_renderer.c \
		   03_game_engine/ennemies/enemy_properties.c \
		   03_game_engine/ennemies/enemy_ai.c \
		   03_game_engine/ennemies/enemy_pathfinding.c \
		   03_game_engine/ennemies/enemy_path_utils.c \
		   03_game_engine/ennemies/enemy_walkable.c \
		   03_game_engine/sprites/entity_manager.c \
		   03_game_engine/sprites/entity_sorter.c \
		   03_game_engine/antialiasing/perform_bilinear.c \
		   03_game_engine/antialiasing/perform_bilinear_optimized.c \
		   03_game_engine/antialiasing/perform_trilinear.c \
		   03_game_engine/antialiasing/perform_fxaa.c \
		   03_game_engine/antialiasing/perform_mlaa.c \
		   03_game_engine/antialiasing/perform_taa.c \
		   03_game_engine/antialiasing/render_scene.c \
		   03_game_engine/antialiasing/aa_passes.c \
		   03_game_engine/antialiasing/aa_guard.c \
		   03_game_engine/antialiasing/draw_aa_notice.c \
		   03_game_engine/antialiasing/aa_helper.c \
		   03_game_engine/doors/doors.c \
		   03_game_engine/doors/doors_utils.c \
		   03_game_engine/doors/update_doors.c \
		   03_game_engine/doors/door_sound.c \
		   03_game_engine/doors/toggle_door.c \
		   03_game_engine/death/death.c \
		   02_state_machine/state_machine.c \
		   02_state_machine/load_menu.c \
		   02_state_machine/load_img.c \
		   02_state_machine/draw_menu/menu_put.c \
		   02_state_machine/draw_menu/put_menu_back.c \
		   02_state_machine/draw_menu/put_menu_exit.c \
		   02_state_machine/draw_menu/put_menu_option.c \
		   02_state_machine/draw_menu/put_menu_start.c \
		   02_state_machine/draw_menu/put_menu_title.c \
		   02_state_machine/state_loader/prosses_dead.c \
		   02_state_machine/state_loader/prosses_exit.c \
		   02_state_machine/state_loader/prosses_game.c \
		   02_state_machine/state_loader/prosses_menu.c \
		   02_state_machine/state_loader/prosses_select.c \
		   02_state_machine/state_loader/end_screen.c \
		   02_state_machine/state_loader/prosses_waited.c \
		   02_state_machine/state_loader/prosses_option.c \
		   02_state_machine/calculate_menu_positions.c \
		   02_state_machine/scale_image.c \
		   03_game_engine/gameplay/random_doors.c \
		   03_game_engine/raycasting/render_colum.c \
		   03_game_engine/gameplay/game_over.c \
		   03_game_engine/gameplay/goal.c \
		   03_game_engine/gameplay/draw_goal.c \
		   03_game_engine/ennemies/enemy_ai_helper.c \
		   utils/clear_img.c \
		   utils/fps_locker.c \
		   utils/get_fps.c \
		   03_game_engine/gameplay/gamplay_events.c \

SRCOBJ = $(SRCFILES:%.c=$(OBJDIR)/%.o)

TOTAL_OBJS := $(words $(SRCOBJ))
PROGRESS_FILE := $(OBJDIR)/.progress
PROGBAR_LEN ?= 30

GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
YELLOW = \033[0;33m
NC = \033[0m

all: $(NAME)

$(NAME): $(MLX) $(LIBFT) $(PLAYER_MOVE) $(AUDIOLIB) $(SRCOBJ)
	@echo "$(GREEN)[cub3D] All project compiled!$(NC)"
	$(CC) $(CFLAGS) $(SRCOBJ) $(ALLLIBS) $(LINKFLAGS) $(LDFLAGS_NOWARN) -o $(NAME) 
	@echo "$(BLUE)\nLinking $(NAME)...$(NC)"
	@echo "$(GREEN)all is DONE$(NC)"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@count=$$(cat $(PROGRESS_FILE) 2>/dev/null || echo 0); \
	total=$(TOTAL_OBJS); [ $$total -le 0 ] && total=1; \
	[ $$count -ge $$total ] && count=0; \
	count=$$((count+1)); echo $$count > $(PROGRESS_FILE); \
	percent=$$(( (count*100)/total )); \
	bar_len=$(PROGBAR_LEN); filled=$$(( (percent*bar_len)/100 )); \
	bar=""; i=0; while [ $$i -lt $$filled ]; do bar="$$bar#"; i=$$((i+1)); done; \
	printf "\r[%-*s] %3d%% (%d/%d) Compiling: %s" $$bar_len "$$bar" $$percent $$count $$total "$<"; \
	[ $$count -eq $$total ] && printf "\n" || true


$(LIBFT):
	@echo "$(BLUE)Building libft...$(NC)"
	$(MAKE) -C $(LIBFTDIR)
	@printf "\n"

$(PLAYER_MOVE):
	@echo "$(BLUE)Building player_move libraries...$(NC)"
	$(MAKE) -C $(PLAYER_MOVEDIR)
	@printf "\n"

$(AUDIOLIB):
	@echo "$(BLUE)Building audio library...$(NC)"
	$(MAKE) -C $(AUDIODIR)
	@printf "\n"

$(MLX):
	@echo "$(BLUE)Building MLX...$(NC)"
	@$(MAKE) -C $(MLXDIR) > /dev/null 2>&1 \
		&& echo "\033[32m[mlx] Build succeeded!\033[0m" \
		|| echo "\033[31m[mlx] Build failed!\033[0m"
	@printf "\n"


$(TEST_BIN_DIR):
	mkdir -p $@

$(TEST_BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(LIBFT) $(MLX) | $(TEST_BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< -I$(INCDIR) -L$(LIBFTDIR) -lft -L$(MLXDIR) -lmlx $(MLX_FLAGS)

valgrind:
	valgrind --track-origins=yes --leak-check=full --log-file=valgrind.log --show-leak-kinds=all --track-fds=all --max-stackframe=21008560 --default-suppressions=yes -s --suppressions=valgrind.supp --gen-suppressions=no ./cub3D maps/good/test_sound.cub
ci-test: \
$(LIBFT) $(MLX) \
$(addprefix $(TEST_BIN_DIR)/test_, $(TESTS))

$(foreach T, $(TESTS), $(eval .PHONY: test_$(T)))
$(foreach T, $(TESTS), $(eval test_$(T): $(TEST_BIN_DIR)/test_$(T)))


clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	@rm -rf $(OBJDIR)
	@$(MAKE) -C $(LIBFTDIR) clean > /dev/null 2>&1
	@$(MAKE) -C $(MLXDIR) clean > /dev/null 2>&1
	@$(MAKE) -C $(PLAYER_MOVEDIR) clean > /dev/null 2>&1
	@$(MAKE) -C $(AUDIODIR) clean > /dev/null 2>&1
	@echo "\033[32m[cub3D] Clean done!\033[0m"

clean-tests:
	@rm -rf $(TEST_BIN_DIR)

fclean: clean
	@echo "$(RED)Cleaning executable and libraries...$(NC)"
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFTDIR) fclean > /dev/null 2>&1
	@$(MAKE) -C $(MLXDIR) clean > /dev/null 2>&1
	@$(MAKE) -C $(PLAYER_MOVEDIR) fclean
	@$(MAKE) -C $(AUDIODIR) fclean > /dev/null 2>&1
	@rm -rf $(TEST_BIN_DIR)
	@echo "\033[32m[cub3D] Full clean done!\033[0m"
	
dev: $(SRCOBJ)
	@$(MAKE) -C $(PLAYER_MOVEDIR) so
	@$(MAKE) -C $(LIBFTDIR) so
	@$(MAKE) -C $(AUDIODIR) so
	@$(CC) $(CFLAGS) $(SRCOBJ) \
		-L$(PLAYER_MOVEDIR) -L$(LIBFTDIR) -L$(MLXDIR) -L$(AUDIODIR) \
		$(PLAYER_MOVEDIR)/player_move.so \
		$(LIBFTDIR)/libft.so \
		$(AUDIODIR)/audiolib.so \
		$(MLXDIR)/libmlx.a $(MLX_FLAGS) $(AUDIO_LINKFLAGS) $(LDFLAGS_NOWARN) \
		-o $(NAME)
	@echo "$(GREEN)Built with dynamic libraries ($(UNAME_S))$(NC)"

doc:
	@echo "\033[33mGenerating documentation...\033[0m"
	@doxygen doc/Doxyfile

re: fclean all

debug: CFLAGS += -DDEBUG
debug: re

parsertest: $(NAME)
	@echo "$(GREEN)Running parser tests on all maps...$(NC)"
	@chmod +x test_maps.sh
	@./test_maps.sh

install_deps:
ifeq ($(UNAME_S), Linux)
	@echo "$(YELLOW)Installing dependencies for Linux...$(NC)"
	@sudo apt-get update
	@sudo apt-get install gcc make xorg libxext-dev libbsd-dev
endif

help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  all      - Build the program"
	@echo "  clean    - Remove object files"
	@echo "  fclean   - Remove object files and executable"
	@echo "  re       - Rebuild everything"
	@echo "  debug      - Build with debug flags"
	@echo "  parsertest - Run parser tests on all maps"
	@echo "  run        - Run cub3D with proper library path"
	@echo "  help       - Show this help"

# Run target with proper library path
run: $(NAME)
ifeq ($(UNAME_S), Darwin)
	@echo "$(GREEN)Running cub3D...$(NC)"
	@export DYLD_LIBRARY_PATH="./libs/audio/openal-soft:$$DYLD_LIBRARY_PATH" && ./$(NAME) $(ARGS)
else
	@echo "$(GREEN)Running cub3D...$(NC)"
	@export LD_LIBRARY_PATH="./libs/audio/openal-soft:$$LD_LIBRARY_PATH" && ./$(NAME) $(ARGS)
endif

# Test audio simple avec diagnostics OpenAL direct
audio-simple: 
	@echo "$(YELLOW)Building simple audio test...$(NC)"
	@$(CC) $(CFLAGS) -I$(AUDIODIR) test/simple_audio_test.c \
		$(AUDIO_LINKFLAGS) \
		-o simple_audio_test
	@echo "$(GREEN)Running simple audio test...$(NC)"
ifeq ($(UNAME_S), Darwin)
	@export DYLD_LIBRARY_PATH="./libs/audio/openal-soft:$$DYLD_LIBRARY_PATH" && ./simple_audio_test
else
	@export LD_LIBRARY_PATH="./libs/audio/openal-soft:$$LD_LIBRARY_PATH" && ./simple_audio_test
endif
	@rm -f simple_audio_test

.PHONY: all clean fclean re debug parsertest install_deps help ci-test run audio-test audio-simple airpods-test smart-audio-test