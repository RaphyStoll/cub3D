/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 20:01:25 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:49:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# include "../libs/audio/audio_types.h"
# include "config.h"
# include <pthread.h>

typedef struct s_qnode	t_qnode;
typedef struct s_data	t_data;
typedef struct s_img	t_img;

typedef struct s_edge_pixel
{
	int	center_color;
	int	right_color;
	int	bottom_color;
	int	color_diff_threshold;
	int	diff_r;
	int	diff_g;
	int	diff_b;
}	t_edge_pixel;

typedef enum e_state_machine
{
	MENU,
	GAME,
	OPTION,
	EXIT,
	DEAD,
	SELECT,
	WON,
	WAITED
}	t_state_machine;

typedef struct s_sound_loop_args
{
	int		buffer_id;
	float	volume;
	bool	is_3d;
	int		*out_src;
}	t_sound_loop_args;

typedef struct s_sound_loops_counted_args
{
	int		buffer_id;
	int		loops;
	float	volume;
	bool	is_3d;
}	t_sound_loops_counted_args;

typedef struct s_sound_one_shot_args
{
	int		buffer_id;
	float	volume;
	bool	is_3d;
	float	x;
	float	y;
	float	z;
	int		*out_src;
}	t_sound_one_shot_args;

typedef struct s_sound
{
	char	*path;
	int		sound_enable;

	// id des sons
	int		ambient;
	int		menu;
	int		menu_switch;
	int		menu_select_game;
	int		menu_select_option;
	int		menu_select_exit;
	int		game_over;
	int		door_closing;
	int		door_opening;
	int		p_footsteps;
	int 	p_breathing_slow;
	int 	p_breathing_medium;
	int 	p_breathing_fast;
	int 	p_heart;
	int		m_footsteps;
	int		m_voices;

	// Sources créées (index dans audio->sources) */
	int		src_ambient;
	int		src_test;
	int		src_enemy[8];
	int		src_menu;
	int		src_menu_select_game;
	int		src_menu_select_option;
	int		src_menu_select_exit;
	int		src_game_over;
	int		src_p_breathing_slow;
	int		src_p_breathing_medium;
	int		src_p_breathing_fast;

	// Pool pour les pas du joueur */
	int		footstep_pool[8];
	int		footstep_pool_size;
	float	footstep_timer;

	// Pulsation du coeur (one-shot périodique)
	int		heart_pool[4];
	int		heart_pool_size;
	float	heart_bpm;
	float	heart_timer;
    
	// Looper générique (N répétitions)
	int		looper_src;
	int		looper_remaining;
	int		looper_active;
	// Etats audio par ennemi (dimension: max_enemies)
	int     mob_audio_size;            // capacité actuelle des tableaux ci-dessous
	float   *m_step_accum;             // accumulateur de distance pour pas par ennemi
	int     *m_footstep_cooldown;      // cooldown frames pas
	int     *m_voice_cooldown;         // cooldown frames voix
}	t_sound;

typedef struct s_img
{
	void			*img;
	char			*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	int				width;
	int				height;
}					t_img;

typedef struct s_box
{
	int	x0;
	int	y0;
	int	x1;
	int	y1;
}	t_box;

typedef enum e_current_state
{
	START_HOVER,
	OPTION_HOVER,
	EXIT_HOVER
}	t_current_state;
typedef struct s_menu
{
	t_current_state current_state;
	bool 	sounds_loaded;
	t_img	background;
	t_img	title;
	t_img	start_button;
	t_img	start_button_hover;
	t_img	option_button;
	t_img	option_button_hover;
	t_img	exit_button;
	t_img	exit_button_hover;
	t_img	option_menu1;
	t_img	option_menu2;
	int		bg_x;
	int		bg_y;
	int		title_x;
	int		title_y;
	int		start_x;
	int		start_y;
	int		option_x;
	int		option_y;
	int		exit_x;
	int		exit_y;
}					t_menu;
typedef struct s_bfs_ctx
{
	int				w;
	int				h;
	int				maxn;
	unsigned char	*visited;
	int				*parent;
	t_qnode			*q;
	int				qh;
	int				qt;
	int				found;
}	t_bfs_ctx;

typedef enum e_aa_type
{
	BILINEAR,
	BILINEAR_OPTIMIZED,
	TRILINEAR,
	FXAA,
	FSAA,
	MLAA,
	SMAA,
	MSAA_2X,
	TAA,
	MSAA_4X,
	SSAA_2X,
	CSAA,
	AA_OVERFLOW
}	t_aa_type;

typedef struct s_fxaa
{
	float	threshold;		// 0.063 - seuil détection bords
	float	reduce_min;		// 1.0/128.0 - réduction minimale
	float	reduce_multi;	// 1.0/8.0 - multiplicateur
	float	span_max;		// 8.0 - portée maximale
}			t_fxaa;

typedef struct s_fxaa_edge
{
	int		min;
	int		max;
	int		sum;
	float	dir_x;
	float	dir_y;
}			t_fxaa_edge;

typedef struct s_taa
{
	float	alpha;			// 0.15 - part de la nouvelle image
	int		*history;		// frame précédente
	int		frame_index;	// index pour séquence
	bool	first_frame;	// première frame
}			t_taa;

// along suit le contour, across le traverse
typedef struct s_mlaa
{
	const int	*src;
	int			*dst;
	int			along;
	int			across;
	int			count;
	int			threshold;
	bool		local;
}				t_mlaa;

typedef struct s_config
{
    t_aa_type	type;
    bool		enabled;
    bool		debug_mode;
    int			intensity;
	float		f_intensity;
	t_fxaa		fxaa;
	t_taa		taa;
}				t_config;

typedef struct s_stats
{
	unsigned long	frame_time_us;
	float			fps_impact;
	t_aa_type		current_algo;
	float			jitter_x;		// offset X actuel
	int				slow_frames;	// images trop lentes de suite
	int				notice_frames;	// images restantes du message
	bool			too_slow;
}					t_stats;

typedef struct s_antialiasing
{
	t_config	config;
	t_stats		stats;
	t_img		tmp_buf;
	unsigned int	*sum;			// somme des passes
	float		jitter_x;
	float		jitter_y;
}				t_aa;

typedef struct s_sprite_params
{
	int		sprite_screen_x;
	int		sprite_height;
	int		sprite_width;
	int		v_move_screen;
	int		draw_start_y;
	int		draw_end_y;
	int		draw_start_x;
	int		draw_end_x;
}	t_sprite_params;

typedef struct s_entity
{
	int		type;
	int		index;
	double	distance;
	double	pos_x;
	double	pos_y;
}			t_entity;

typedef struct s_enemy
{
	double	pos_x;
	double	pos_y;
	int		is_active;
	float	volume;
	double	distance;
	double	angle;
	double	scale;
	int		z_offset;
	int		prev_value;
	unsigned long	last_time;
}	t_enemy;

typedef struct s_sprite
{
	double	pos_x;
	double	pos_y;
	char	type;
	double	distance;
	double	angle;
	double	scale;
	int		z_offset;
	int		is_active;
}	t_sprite;

typedef enum e_door_state
{
	DOOR_CLOSED,
	DOOR_OPENING,
	DOOR_OPEN,
	DOOR_CLOSING
}	t_door_state;

typedef struct s_door_hit
{
	int		door_index;
	double	distance;
	double	wall_x;
	int		hit_side;
	int		map_x;
	int		map_y;
}	t_door_hit;

typedef struct s_cell_point
{
	int		px;
	int		py;
	double	corners[4][2];
}	t_cell_point;

typedef struct s_point_in_rect_vars
{
	int		i;
	int		j;
	double	edge_x;
	double	edge_y;
	double	to_point_x;
	double	to_point_y;
	double	cross_product;
}	t_point_in_rect_vars;

typedef struct s_rect
{
	double	min_x;
	double	min_y;
	double	max_x;
	double	max_y;
}	t_rect;

typedef struct s_rotated_cell_ctx
{
	int		cell_size;
	double	enlarged_cell_size;
	int		center_x;

	int		center_y;
	double	angle;
	double	rx;
	double	ry;
	double	rotated_corners[4][2];
	int		screen_center_x;
	int		screen_center_y;
	t_rect	bbox;
}	t_rotated_cell_ctx;

typedef struct s_bounds
{
	int		min_x;
	int		max_x;
	int		min_y;
	int		max_y;
	int		i;
	int		j;
}	t_bounds;

typedef struct s_point
{
	double	x;
	double	y;
}	t_point;

typedef struct s_triangle
{
	t_point	a;
	t_point	b;
	t_point	c;
}	t_triangle;

typedef struct s_triangle_params
{
	int		center_x;
	int		center_y;
	double	angle;
	int		triangle_height;
	int		triangle_base;
}	t_triangle_params;

typedef struct s_fade
{
	int		center_x;
	int		center_y;
	double	max_dist;
	double	fade_ratio;
	double	fade_start;
}	t_fade;

typedef struct s_blur_calc
{
	double	center_x;
	double	center_y;
	double	max_distance;
	double	inv_gradient;
}	t_blur_calc;

typedef struct s_keys
{
	bool	w;
	bool	a;
	bool	s;
	bool	d;
	bool	right;
	bool	left;
	bool	tab;
	bool	space;
	bool	shift;
	bool	m;
	bool	e;
	bool	v;
	bool	enter;
	bool	k;
	bool	j;
	bool	h;
}	t_keys;


typedef struct s_blur_lookup
{
	double	*sqrt_table;
	int		table_size;
	double	scale_factor;
}	t_blur_lookup;

typedef struct s_blur_cache_entry
{
	double	radius;
	double	gradient;
	t_img	*filter;
	bool	in_use;
	int		last_used_frame;
}	t_blur_cache_entry;

typedef struct s_blur_cache
{
	t_blur_cache_entry	entries[BLUR_CACHE_SIZE];
	int					current_frame;
	bool				enabled;
}	t_blur_cache;

/* full definition of qnode */
typedef struct s_qnode
{
	int		x;
	int		y;
}				t_qnode;


typedef struct s_render_job
{
	t_data  *data;
	int     x_start;
	int     x_end;
}   t_render_job;

typedef enum	e_death_state
{
	OSCILLATION,
	FALLING,
	DIE,
	GAME_OVER,
	RELOAD
}	t_death_state;
typedef struct s_death
{
	bool			isdead;
	int				angle;
	int				delta_angle;
	t_death_state	state;
	int				x_osc;
	double			speed_cpy;
	double			rot_cpy;
}	t_death;
typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	double	movespeed;
	double	rotspeed;
	unsigned int heart_pulse;
}	t_player;

typedef struct s_ray
{
	double	camera_x;
	double	cam_x_l;
	double	cam_x_q1;
	double	cam_x_m;
	double	cam_x_q3;
	double	ray_dir_x;
	double	ray_dir_y;
	double	ray_start_x;
	double	ray_start_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	perp_wall_dist;
	double	segment_dist;
	double	total_dist;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
	int		line_height;
	int		draw_start;
	int		draw_end;
	int		reflection_count;
	/* Distance jusqu'au premier obstacle rencontré sur le rayon (miroir inclus) */
	double	first_occluder_dist;
	double	door_open_offset;
	char	hit_type;
	char	final_wall_type;
}	t_ray;

typedef struct s_cell_params
{
	int		color;
	double	radius;
	double	cell_dist;
	int		view_radius;
}	t_cell_params;

typedef struct s_draw_params
{
	int		draw_start;
	int		draw_end;
	int		line_height;
	int		tex_x;
	double	shadingFactor;
	double	open_percentage;
}	t_draw_params;

typedef struct s_map
{
	char	**grid;
	char	**backup;
	int		width;
	int		height;
	char	*north_texture;
	char	*south_texture;
	char	*west_texture;
	char	*east_texture;
	char	*floor_texture;
	char	*ceiling_texture;
	char	*door_texture;
	int		floor_color;
	char	*enemy_texture;
	char	*sprite_textures[8];
	int		ceiling_color;
	int		has_floor_texture;
	int		has_ceiling_texture;
}	t_map;

typedef struct s_textures
{
	t_img	north;
	t_img	south;
	t_img	east;
	t_img	west;
	t_img	floor;
	t_img	ceiling;
	t_img	enemy;
	t_img	sprites[8];
}	t_textures;

typedef struct s_debug
{
	unsigned long	memory;
}	t_debug;

typedef struct s_door
{
	int		x;
	int		y;
	int		state;
	double	open_percentage;
	int		timer;
	int		door_type;
	int		player_side;
}	t_door;

typedef struct s_poly
{
	float	a;
	float	b;
	float	c;
	float	d;
	int		x;
}	t_poly;

typedef struct s_sprite_config
{
	int		id;
	char	*texture_path;
}	t_sprite_config;

typedef enum e_mode
{
	MODE_3D,
	MODE_2D,
	MODE_HYBRID
}	t_mode;

typedef struct s_goal
{
	bool			active;
	int				total;
	int				found;
	int				elapsed;
	unsigned long	last_tick;
	int				message_left;
}	t_goal;

typedef struct s_waiting
{
	unsigned long	since;
	bool			hinted;
}	t_waiting;

typedef struct s_text
{
	int	x;
	int	y;
	int	scale;
	int	color;
}	t_text;

typedef struct s_menu_text
{
	double	x;
	double	y;
	double	unit;
}	t_menu_text;

typedef struct s_area
{
	int	x;
	int	y;
	int	width;
	int	height;
}	t_area;

typedef struct s_data
{
	void			*mlx;
	void			*win;
	t_img			img;
	t_player		player;
	t_map			map;
	t_textures		textures;
	t_keys			keys;
	t_debug			debug;
	t_mode			render_mode;
	int				debug_mode;
	int				floor_color;
	int				ceiling_color;
	unsigned long	tv;
	double			*z_buffer;
	unsigned long	frameid;
	t_sprite		*sprites;
	int				sprite_count;
	int				max_sprites;
	t_sprite_config	sprite_configs[8];
	int				sprite_config_count;
	int				minimap_enabled;
	t_img			minimap_img;
	t_img			*blur_filter;
	double			blur_radius;
	double			blur_gradient;
	t_blur_lookup	blur_lookup;
	t_blur_cache	blur_cache;
	bool			blur_dirty;
	double			fps;
	unsigned long	last_frame_time;
	t_door			doors[MAX_DOORS];
	int				door_count;
	t_img			door_texture;
	int				door_open_timer;
	t_enemy			*enemies;
	int				enemy_count;
	int				max_enemies;
	t_ray			*ray;
	t_aa			aa;
	t_audio_system	audio_system;
	t_sound			sounds;
	bool			audio_initialized;
	t_death			death;
	char			*map_file_path;
	bool			is_mt;
	int				rand;
	t_state_machine	state;
	t_menu			menu;
	bool			tab_options_enable;
	bool			player_is_dead;
	char			**cub_file;
	char			**map_paths;
	int				map_count;
	int				map_index;
	t_goal			goal;
	t_waiting		waiting;
}	t_data;

typedef struct s_path_req
{
	t_data	*data;
	int		sx;
	int		sy;
	int		tx;
	int		ty;
	int		nx;
	int		ny;
}	t_path_req;

typedef struct s_map_load
{
	int		fd;
	char	*line;
	int		map_started;
	int		i;
	int		j;
	int		index;
}	t_map_load;


typedef struct s_player_char
{
	char	c;
	int		i;
	int		j;
	int		player_found;
}	t_player_char;

typedef struct s_zero_cnt
{
	int	x;
	int	y;
	int	count;
}	t_zero_cnt;

typedef struct s_wall_selct
{
	t_img	*tex;
	int		tex_x;
	int		tex_y;
	char	*pixel_ptr;
	int		color;
	int		variation;
	int		base_silver;
}	t_wall_select;

typedef struct s_pixel
{
	int		x;
	int		y;
	int		new_color;
	double	alpha;
}	t_pixel;

typedef struct s_pixel_blur
{
	int		x;
	int		y;
	double	radius;
}	t_pixel_blur;


typedef struct s_cache_data
{
	double	radius;
	double	gradient;
	int		index;
}	t_cache_data;

typedef struct	s_blur_simd
{
	int		base_color;
	int		filter_color;
	int		alpha;
	int		r_base;
	int		g_base;
	int		b_base;
	int		r_final;
	int		g_final;
	int		b_final;
	double	alpha_ratio;
}	t_blur_simd;

typedef struct s_blend_pixel
{
	double	alpha_ratio;
	int		r_base;
	int		g_base;
	int		b_base;
	int		r_final;
	int		g_final;
	int		b_final;
}	t_blend_pixel;

typedef struct s_rotate
{
	int				cx;
	int				cy;
	int				x;
	int				y;
	int				xt;
	int				yt;
	int				xr;
	int				yr;
	unsigned int	color;
}	t_rotate;

typedef struct s_door_draw
{
	int		tex_x;
	int		tex_y;
	int		y;
	int		color;
}	t_draw_door;

typedef struct s_cf_draw
{
	int		x;
	int		y;
	int		tex_x;
	int		tex_y;
	double	ray_dir_x0;
	double	ray_dir_y0;
	double	ray_dir_x1;
	double	ray_dir_y1;
	int		p;
	double	pos_z;
	double	row_distance;
	double	floor_x;
	double	floor_y;
	int		color;
	double	floor_step_y;
	double	floor_step_x;
}	t_cf_draw;

typedef struct s_mt
{
	t_data			*data;
	pthread_t		*threads;
	t_render_job	*jobs;
	bool			*flags;
	int				chunk;
	int				width;
}	t_mt;

typedef struct s_sprite_render
{
	int		y;
	int		tex_y;
	int		color;
	double	alpha;
}	t_sprite_render;


typedef struct s_sprite_draw
{
	t_img	*texture;
	double	transform_x;
	double	transform_y;
	int		draw_params[8];
	int		stripe;
	int		stripe_end;
}	t_sprite_draw;

typedef struct s_sprite_pxl
{
	int		stripe;
	int		*draw_params;
	char	sprite_type;
}	t_sprite_pxl;

typedef struct s_sprite_column
{
	int		stripe;
	double	transform_y;
}	t_sprite_column;

typedef struct s_sprite_draw_p
{
	int	sprite_height;
	int	sprite_width;
	int	sprite_screen_x;
	int	v_move_screen;
	int	draw_start_y;
	int	draw_end_y;
}	t_sprite_draw_p;

typedef struct s_draw_rot_cell
{
	int	map_x;
	int	map_y;
	int	color;
	int	view_radius;
}	t_draw_rot_cell;

typedef struct s_cross_product
{
	int		j;
	double	edge_x;
	double	edge_y;
	double	to_point_x;
	double	to_point_y;
	double	cross_product;
}	t_cross_product;

typedef struct s_rot_pt
{
	double	x;
	double	y;
	double	angle;
	double	*rx;
	double	*ry;
}	t_rot_pt;

typedef struct s_rot_corner
{
	int		center_x;
	int		center_y;
	double	angle;
	double	half_size;
}	t_rot_corner;

typedef struct s_pxl_fade
{
	int		i;
	int		j;
	int		color;
	double	alpha;
}	t_pxl_fade;

typedef struct s_load_file
{
	int			fd;
	char		*line;
	size_t		cap;
	size_t		len;
	char		**new_arr;
}	t_load_file;

struct s_double_tex
{
	int		left_width;
	int		right_start;
	double	movement;
	double	left_limit;
	double	right_limit;
}	;

typedef struct s_door_ray
{
	int		door_index;
	double	open;
	double	dist;
	double	hit_x;
	double	hit_y;
	double	impact_frac;
	double	dir_component;
	int		door_type;
	double	double_left_limit;
	double	double_right_limit;
	double	movement;
	double	blocked_width;
}	t_door_ray;

typedef struct s_rdm_door
{
	int	door_index;
	int	px;
	int	py;
	int	on_same_tile;
}	t_rdm_door;
#endif
