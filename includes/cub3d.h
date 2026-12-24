/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 21:02:38 by blucken           #+#    #+#             */
/*   Updated: 2025/11/26 18:31:37 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
# include <pthread.h>

# include "config.h" 
# include "debug.h"
# include "error_string.h"
# include "ft_debug.h"
# include "keycodes.h"
# include "libft.h"
# include "platform.h"
# include "types.h"
# include "../libs/player_move/player_move.h"
# include "../libs/audio/audio.h"
# include "../libs/audio/audio_types.h"

# if OS_MAC
#  include "../minilibx_opengl/mlx.h"
# else
#  include "../minilibx-linux/mlx.h"
# endif


int				main(int argc, char **argv);
int				exit_handler(t_data *data);
void			init_data(t_data *data);
void			cleanup(t_data *data);
void			cleanup_mlx(t_data *data);
void			init_doors(t_data *data);
t_ray			*init_ray(t_data *data);
int				parse_map(t_data *data, char *file_path);
int				parse_sound(t_data *data);
bool			extract_sound_data(t_data *data);
bool			load_all_sounds(t_data *data);
int				parse_color(char *line);
int				check_if_texture_path(char *str);
int				validate_texture_extension(char *texture_path);
int				check_duplicate_textures(t_data *data);
int				parse_identifier(t_data *data, char *line);
int				parse_map_config(t_data *data);
int				validate_no_content_after_map_config(t_data *data);
int				check_duplicate_texture_definitions(t_data *data, char *identifier);
int				validate_file_content_order(t_data *data);
int				validate_file_characters(t_data *data);
int				validate_no_trailing_content(char *file_path);
void			initialize_player(t_data *data, int y, int x, char direction);
int				parse_map_grid(t_data *data);
int				validate_no_content_after_map(t_data *data, int index);
int				count_map_lines(int fd, char *line);
int				parse_map_from_file(t_data *data);
int				load_texture(t_data *data, t_img *img, char *path);
int				load_textures(t_data *data);
int				load_all_textures(t_data *data);
int				create_rgb(int r, int g, int b);
unsigned long	get_fps(t_data *data);
time_t			get_time_in_ms(void);
void			debug_print_file(const char *filename);
void			debug_color_values(int color, const char *label);
void			print_debug_info(t_data *data);
void			check_memory_usage(t_data *data);
void			print_detailed_map_info(t_data *data);
void			debug_map_loading(char *line, int line_num, const char *stage);
int				check_color_validity(t_data *data);
void			print_map_debug(t_data *data);
void			debug_color(int color, const char *name);
int				verify_colors(t_data *data);
void			test_color_implementation(void);
void			safe_free(void **ptr);
void			free_2d_array(char ***array);
void			check_alloc(void *ptr, t_data *data);
void			*safe_malloc(size_t size, t_data *data);
void			*safe_malloc_array(size_t count, size_t size, t_data *data);
int				is_empty_line(char *line);
int				detect_doors(t_data *data);
int				handle_wall_texture(t_data *data, char **tokens);
int				handle_floor_ceiling(t_data *data, char **tokens, char *line);
int				handle_door_sprite(t_data *data, char **tokens);
int				validate_required_config(t_data *data);
int				is_map_line(char *line);
int				validate_map_walls(t_data *data);
int				validate_player_position(t_data *data);
int				flood_fill_validation(t_data *data, int start_x, int start_y);
int				is_valid_map_char(char c);
int				process_map_for_sprites(t_data *data);
int				get_sprite_texture_id(t_data *data, int sprite_id);
int				count_map_dimensions(t_data *data, char *first_line);
int				load_map_from_stream(t_data *data, char *first_line);
int				find_map_start_position(char *first_map_line);
int				is_valid_map_line(char *line);
char			*get_first_map_line(t_data *data);
void			initialize_map_data(t_data *data);
int				count_total_zeros(t_data *data, int *out_x, int *out_y, int count);
int				flood_fill_count(t_data *data, int x, int y);
void			put_pixel(t_img *img, int x, int y, int color);
void			draw_ceiling_floor(t_data *data);
void			draw_ceiling_color(t_data *data);
void			draw_ceiling_texture(t_data *data);
void			draw_floor_texture(t_data *data);
void			draw_floor_color(t_data *data);
void			draw_floor_and_ceiling(t_data *data);
void			render_column(t_data *data, t_ray *ray, int x);
bool			rendering(t_data *data);
bool			render_debug_2d(t_data *data);
bool			render_3d(t_data *data);
bool			state_machine(t_data *data);
bool			load_game(t_data *data);
bool			load_menu(t_data *data);
double			fit_ratio(int width, int height);
bool			scale_image(t_data *data, t_img *img, double ratio);
bool			load_image(t_img *img, const char *path, t_data *data);
bool			render_hybrid(t_data *data);
void            render_walls_mt(t_data *data);
void			move_forward(t_movectx *ctx);
void			move_backward(t_movectx *ctx);
void			move_left(t_movectx *ctx);
void			move_right(t_movectx *ctx);
void			rotate_player(t_movectx *ctx, double angle);
int				handle_key(const int keycode, t_data *data);
int				handle_key_release(const int keycode, t_data *data);
int				render_key(t_data *data);
int				handle_mouse_move(int x, int y, void *param);
int				handle_mouse_button(int button, int x, int y, void *param);
void			setup_ray(t_ray *ray, const t_data *data, double cam_x);
void			init_dda(t_ray *ray, const t_player *player);
void			init_dda_from_point(t_ray *ray, double start_x, double start_y);
void			perform_dda(t_ray *ray, t_data *data, int steps,
					int total_steps);
int				handle_mirror_reflection(t_ray *ray);
void			calculate_virtual_camera(double player_x, double player_y,
					double mirror_x, double mirror_y, int side,
					double *camera_x, double *camera_y);
double			calculate_mirror_distance(double player_x, double player_y,
				double mirror_x, double mirror_y,
				double final_x, double final_y);
int				compute_line_height(double perp_dist, int screen_height);
double			compute_perp_dist(t_ray *ray, t_player *player);
void			compute_draw_limits(int line_height, int screen_height,
					int *draw_start, int *draw_end);
int				select_wall_color(t_data *data, t_ray *ray,
					int y, int line_height);
int				shade_color(int color, int side);
void			move_player(t_data *data);
void			rotate_camera(t_data *data, double angle);
int				is_valid_position(t_data *data, double x, double y);
void			debug_player_position(t_data *data);
bool			player_move_forward(t_data *data);
bool			player_move_backward(t_data *data);
bool			player_strafe_left(t_data *data);
bool			player_strafe_right(t_data *data);
void			pixel_put_blend(t_img *img, t_pixel p);
void			init_minimap(t_data *data);
void			draw_minimap(t_data *data);
void			clear_minimap(t_data *data);
void			draw_player_marker(t_data *data);
void			draw_rotated_cell(t_data *data, t_draw_rot_cell d);
void			apply_minimap_fade(t_data *data);
void			merge_minimap_to_main_image(t_data *data);
int				is_valid_map_position(t_data *data, int x, int y,
					int view_radius);
double			get_alpha_from_color(int color);
t_rect			calculate_rotated_corners(double corners[4][2], t_rot_corner r);
int				is_point_inside_rect(double corners[4][2], int px, int py);
double			calculate_pixel_opacity(double dist_center, double radius,
					double cell_dist, int view_radius);
void			rotate_point(t_rot_pt r);
void			fill_rotated_cell(t_data *data, t_rect bbox,
					double corners[4][2], t_cell_params params);
bool			apply_movement(t_data *data, double new_x, double new_y);
void			apply_blur(t_data *data);
void			cleanup_blur_filter(t_data *data);
void			set_blur_params(t_data *data, double radius, double gradient);
void			init_blur_params(t_data *data);
t_img			*create_blur_filter(t_data *data, double radius,
					double gradient);
t_img			*allocate_filter_image(t_data *data);
void			fill_filter_pixel(t_img *filter, t_pixel_blur p,
					t_blur_calc *calc, t_blur_lookup *lookup);
void			merge_filter_with_image(t_data *data, t_img *filter);
void			init_blur_lookup(t_data *data);
void			cleanup_blur_lookup(t_data *data);
double			fast_sqrt(t_blur_lookup *lookup, double value);
void			init_blur_cache(t_data *data);
void			cleanup_blur_cache(t_data *data);
t_img			*get_cached_filter(t_data *data, double radius,
					double gradient);
void			cache_filter(t_data *data, double radius, double gradient,
					t_img *filter);
void			process_blur_simd(t_data *data, t_img *filter);
void			debug_mirror_ray(t_ray *ray, int x);
void			debug_texture_calculation(t_ray *ray, double wall_x, int tex_x);
void			draw_sprites(t_data *data);
void			draw_enemies(t_data *data);
void			draw_all_entities(t_data *data);
void			draw_sprite_from_texture(t_data *data, t_sprite *sprite);
void			draw_sprite(t_data *data, t_enemy *enemy);
int				in_bounds(t_data *data, int x, int y);
int				alloc_bfs_buffers(t_data *data, t_bfs_ctx *c);
void			cleanup_ctx(t_bfs_ctx *c);
int				push_start(t_path_req *r, t_bfs_ctx *c);
void			init_enemies(t_data *data);
int				add_enemy(t_data *data, int x, int y);
int				add_sprite(t_data *data, double x, double y, char type);
void			calculate_sprite_positions(t_data *data);
t_img			*get_sprite_texture(t_data *data, char type);
void			draw_sprite_pixels(t_data *data, t_img *texture,
					t_sprite_params *params, double transform_y);
void			set_enemy_size(t_data *data, int index, double scale,
					int z_offset);
void			sort_entities_by_distance(t_entity *entities, int entity_count);
int				collect_entities(t_data *data, t_entity *entities);
void			process_sprite_movement(t_data *data, t_sprite *sprite);
void			calculate_sprite_transform(t_data *data, t_sprite *sprite,
					double *transform_x, double *transform_y);
void			calculate_sprite_dimensions(t_sprite *sprite,
					double transform_y, int *sprite_height, int *sprite_width);
void			setup_draw_params(t_sprite *sprite, double transform_x,
					double transform_y, int *draw_params);
void			cleanup_aa(t_data *data);
void			cleanup_ray(t_data *data);
void			perform_bilinear(t_data *data);
void			perform_bilinear_optimized(t_data *data);
void			perform_trilinear(t_data *data);
void			perform_fxaa(t_data *data);
void			perform_mlaa(t_data *data);
void			perform_smaa(t_data *data);
void			perform_taa(t_data *data);
void			render_scene(t_data *data);
int				aa_passes(t_data *data);
const float		*aa_offset(t_data *data, int pass);
void			resolve_passes(t_data *data, int passes);
unsigned long	get_real_time_us(void);
const char		*aa_name(t_data *data);
void			aa_guard(t_data *data);
void			announce_aa(t_data *data);
void			draw_aa_notice(t_data *data);
int				get_img_color(const t_img *img, int x, int y);
int				get_luminance(int color);
int				mix_colors(int a, int b, int part);
void			color_range(const int *pixels, int shift, int *range);
void			copy_to_tmp(t_data *data);
void			perform_bilinear(t_data *data);
void			aa_switch(t_data *data);
void			increment_current_aa(t_data *data);
void			increment_intensity(t_data *data);
bool			init_aa(t_data *data);
int				audio_stop_all_sources(t_audio_system *audio);
void			rotate_img(t_data *data, int angle);
int				game_start_intro_music(t_data *data);
void			game_check_intro_music(t_data *data);
bool			game_audio_controller(t_data *data);
int				game_toggle_all_sounds(t_data *data);
void			game_audio_cleanup(t_data *data);
int				game_audio_init(t_data *data);
void			game_print_openal_devices(void);
void			game_print_openal_context_info(t_audio_system *audio);
void			game_test_audio_output(t_audio_system *audio);
void			game_test_simple_beep(t_audio_system *audio);
void			game_run_full_audio_diagnostics(t_audio_system *audio);
int				game_audio_init_with_best_device(t_data *data);
void			game_print_audio_routing_info(t_data *data);
int				game_toggle_all_sounds(t_data *data);
void			game_check_intro_music(t_data *data);
void			check_intro_music(t_data *data);
bool			game_audio_controller(t_data *data);
bool			put_menu_background(t_data *data);
bool			put_menu_title(t_data *data);
bool			put_menu_start_button(t_data *data);
bool			put_menu_start_button_hover(t_data *data);
bool			put_menu_option_button(t_data *data);
bool			put_menu_option_button_hover(t_data *data);
bool			put_menu_exit_button(t_data *data);
bool			put_menu_exit_button_hover(t_data *data);
bool			update_menu_display(t_data *data, int new_state);
bool			update_menu_display_optimized(t_data *data, int old_state, int new_state);
int			is_adjacent_to_door(t_data *data, int *door_index);
void			determine_player_door_side(t_data *data, int door_index);
void			toggle_door(t_data *data);
void			update_doors(t_data *data);
int			door_index_at(t_data *data, int map_x, int map_y);
int			is_door_passable(t_data *data, int x, int y);
double			door_clamp_ratio(double value);
int				door_clamp_index(int value, int max);
void			draw_door(t_data *data, t_ray *ray, int x);
void			enemy_ai_update_one(t_data *data, t_enemy *enemy);
void			enemy_ai_update_all(t_data *data);
int				enemy_find_next_step_struct(t_path_req *req);
int				is_walkable_for_enemy(t_data *data, int x, int y);
char			**backup_map_grid(t_data *data);
void			free_map_backup(t_data *data);
void			restore_map_after_flood_fill(t_data *data, char **backup);
void			death(t_data *data);
void			camera_up(t_data *data, int n);
void			camera_down(t_data *data, int n);
float			compute_poly3(t_poly p);
void			config_key(const int keycode, t_data *data);
void			audio_key(int keycode, t_data *data);
int				validate_map_structure(t_data *data);
int				initialize_game_objects(t_data *data);
int				initialize_sprites(t_data *data);
int				textures_loader(t_data *data);
int				validate_border_columns(t_data *data);
int				validate_border_rows(t_data *data);
int				skip_line_config(char *line, int *map_started);
int				count_map_lines(int fd, char *line);
int				load_map_content(t_data *data, int *p);
int				is_space_at_border(t_data *data, int x, int y);
int				check_flood_fill_bounds(t_data *data, int x, int y);
int				process_walkable_cell(t_data *data, int x, int y);
int				is_cell_walkable(char cell);
t_img			*get_wall_texture(t_data *data, t_ray *ray);
double			calculate_wall_x(t_data *data, t_ray *ray);
int				calculate_tex_x(t_img *tex, double wall_x);
int				calculate_tex_y(t_img *tex, int y,
					int line_height, int screen_height);
int				check_map_bounds(t_ray *ray, t_data *data);
int				check_wall_hit(t_ray *ray, t_data *data);
void			*render_job_worker(void *arg);
void			mt_prepare(bool *flags, int count);
void			mt_join(pthread_t *threads, bool *flags);
void			mt_dispatch(t_mt m);
bool			load_sound_rel(t_data *data, const char *rel,
					int *out_id, const char *err_msg);
bool			load_menu(t_data *data);
bool			calculate_menu_positions(t_data *data);
bool			sound_play_loop(t_data *d, t_sound_loop_args args);
bool			sound_stop_source(t_data *data, int source_index);
bool			sound_stop_menu(t_data *data);
bool			sound_stop_ambient(t_data *data);
bool			sound_stop_breathing(t_data *data);
void			start_menu(t_data *data);
int				handle_key_menu(const int keycode, t_data *data);
int				handle_key_release_menu(const int keycode, t_data *data);
void 			screen_exit_hover(t_data *data);
void			screen_option_hover(t_data *data);
void			screen_start_hover(t_data *data);
int				move_mouse_to_center(void *mlx, void *win, int w, int h);
int				move_mouse_to_center(void *mlx, void *win, int w, int h);
int				mouse_hide(void *mlx, void *win);
void			valid_menu_choice(t_data *data);
void			select_menu(t_data *data, bool up_or_down);
int				handle_key_option_menu(const int keycode, t_data *data);
bool			load_footstep_sounds(t_data *data);
bool			sound_play_one_shot(t_data *d, t_sound_one_shot_args a);
void			update_player_heart_pulse(t_data *data, float dt, bool moving);
bool			sound_play_footstep(t_data *d, float base_volume);
void			draw_text(t_img *img, t_text t, const char *text);
void			draw_centered(t_img *img, t_text t, const char *text);
double			menu_text_width(const char *text, double unit);
void			draw_menu_text(t_img *img, t_menu_text t, const char *text);
int				text_width(const char *text, int scale);
void			fill_rect(t_img *img, t_area r, int color);
void			draw_scaled(t_img *dst, const t_img *src, t_area r, bool lit);
void			init_goal(t_data *data);
void			update_goal(t_data *data);
void			draw_goal(t_data *data);
void			cleanup_map(t_data *data);
void			change_map(t_data *data, int index);
void			map_name(const char *path, char *name, int size);
void			leave_game(t_data *data);
void			play_menu_music(t_data *data);
void			replay_map(t_data *data);
int				handle_key_select(const int keycode, t_data *data);
int				handle_key_end(const int keycode, t_data *data);
void			draw_select(t_data *data);
bool			show_end_screen(t_data *data, char *path);
bool			prosses_select(t_data *data);
bool			prosses_won(t_data *data);
bool			draw_end_picture(t_data *data, char *path,
					const char *next);
bool			prosses_waited(t_data *data);
void			start_waiting(t_data *data);
bool			prosses_dead(t_data *data);
bool			prosses_menu(t_data *data);
bool			prosses_game(t_data *data);
bool			prosses_exit(t_data *data);
bool			prosses_option(t_data *data);
bool			put_menu_title(t_data *data);
bool			put_menu_option_button_hover(t_data *data);
bool			put_menu_background(t_data *data);
bool			put_menu_exit_button_hover(t_data *data);
bool			put_menu_start_button_hover(t_data *data);
int				get_pixel_color(t_data *data, int x, int y);
void			set_pixel_color(t_data *data, int x, int y, int color);
void			cleanup_minimap(t_data *data);
void			calculate_fps(t_data *data);
int				is_door_at(t_data *data, int map_x, int map_y);
void			gameplay_events(t_data *data);
void			print_game_over(t_data *data);
bool			fps_locker(void);
void			random_doors_opening(t_data *data);
int				check_margin_collisions(t_data *data, double x,
					double y, double margin);
double			get_effective_speed(t_data *data);
void			draw_tab_options(t_data *data);
void			draw_shortcut(t_data *data);

void			cleanup_menu(t_data *data);
bool			load_cub_file(t_data *data, char *file_path);
void			play_door_sound(t_data *data, bool state, int door_index);
void			play_mob_cry(t_data *data);
void			play_and_update_mob_footstep(t_data *data,
					t_sound_one_shot_args l, int index);
double			calculate_enemi_dist(t_data *data, int index);
void			enemy_ai_update_all(t_data *data);
void			enemy_update_sound(t_data *data, int index);
void			draw_menu_back(t_data *data, int i_y, int i_x, int height, int width);
void			draw_all_background(t_data *data);
#endif