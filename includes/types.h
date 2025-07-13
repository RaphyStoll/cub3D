/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:04:17 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/13 17:10:12 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# define MAX_DOORS 50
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

/**
 * @brief type de AA
 * classer du plus simple au plus dur (source: Claude Sonnet 4)
 * 
 */
typedef enum e_aa_type
{
	NONE,
	BILINEAR,
	FXAA,
	MSAA_2X,
	TAA,
	MSAA_4X,
	SSAA_2X
}	t_aa_type;

typedef struct s_fxaa
{
	float	threshold;	// 0.063 - seuil détection bords
	float	reduce_min;	// 1.0/128.0 - réduction minimale
	float	reduce_multi;	// 1.0/8.0 - multiplicateur
	float	span_max;	// 8.0 - portée maximale
}			t_fxaa;

typedef struct s_taa
{
	float	alpha;			// 0.15 - blend factor
	float	jitter_scale;	// 0.5 - amplitude jittering
	t_img	history_buffer;	// frame précédente
	float	jitter_x;		// offset X actuel
	float	jitter_y;		// offset Y actuel
	int		frame_index;	// index pour séquence
	bool	first_frame;	// première frame
}			t_taa;

typedef struct s_msaa
{
	int		samples;			// 2 ou 4 échantillons
	float	sample_offsets[8];	// offsets X,Y pour échantillons
	t_img	sample_buffer;		// buffer haute résolution
}			t_msaa;

typedef struct s_config
{
    t_aa_type		type;
    bool			enabled;
    bool			debug_mode;
    float			intensity;		// 0.0-1.0
    

    t_fxaa		fxaa;
    t_taa		taa;
    t_msaa		msaa;
}				t_config;

typedef struct s_stats
{
	unsigned long	frame_time_us;
	float			fps_impact;
	t_aa_type		current_algo;
}					t_stats;

typedef struct s_antialiasing
{
	t_config	config;
	t_stats		stats;
	t_img		tmp_buf;
}				t_aa;

typedef struct s_keys
{
	bool			w;
	bool			a;
	bool			s;
	bool			d;
	bool			right;
	bool			left;
	bool			tab;
	bool			space;
	bool			shift;
	bool			m;
	bool			e;
	bool			v;
}					t_keys;


typedef struct s_player
{
	double			pos_x;
	double			pos_y;
	double			dir_x;
	double			dir_y;
	double			plane_x;
	double			plane_y;
	double			movespeed;
	double			rotspeed;
}					t_player;

typedef struct s_ray
{
	double			camera_x;
	double			cam_x_l;		// offset X cam pour rayon tout à gauche
	double			cam_x_q1;		// offset X cam pour rayon à 1/4 d’écran
	double			cam_x_m;		// offset X cam pour rayon du milieu
	double			cam_x_q3;		// offset X cam pour rayon à 3/4 d’écran
	double			ray_dir_x;		// dir X du rayon
	double			ray_dir_y;		// dir Y du rayon
	int				map_x;			// case X de la map où passe le rayon
	int				map_y;			// case Y de la map où passe le rayon
	double			side_dist_x;	// dist cam à la prochaine grille verticale
	double			side_dist_y;	// dist cam à la next grille horizontale
	double			delta_dist_x;	// dist pour traverser une case en X
	double			delta_dist_y;	// dist pour traverser une case en Y
	double			perp_wall_dist;	// dist perpendiculaire jusqu’au mur touché
	int				step_x;			// pas en X (+1 ou -1)
	int				step_y;			// pas en Y (+1 ou -1)
	int				hit;			// mur touché ? (0=non,1=oui)
	int				side;			// côté touché (0=X,1=Y)
	int				line_height;	// hauteur de la tranche mur
	int				draw_start;		// y de début du dessin
	int				draw_end;		// y de fin du dessin
}					t_ray;

typedef struct s_map
{
	char			**grid;
	int				width;
	int				height;
	char			*north_texture;
	char			*south_texture;
	char			*west_texture;
	char			*east_texture;
	char			*floor_texture;
	char			*ceiling_texture;
	char			*door_texture;
	int				floor_color;
	int				ceiling_color;
	int				has_floor_texture;
	int				has_ceiling_texture;
}					t_map;

typedef struct s_textures
{
	t_img			north;
	t_img			south;
	t_img			east;
	t_img			west;
	t_img			floor;
	t_img			ceiling;
}					t_textures;

typedef struct s_debug
{
	unsigned long	memory;
}					t_debug;

typedef struct s_door
{
	int				x;
	int				y;
	int				state;
	double			open_percentage;
	int				timer;
	int				door_type;
	int				player_side;
}					t_door;

typedef struct s_sprite
{
	double			x;
	double			y;
	int				texture_id;
	double			distance;
	char			*texture_path;
}					t_sprite;

typedef struct s_sprite_config
{
	int				id;
	char			*texture_path;
}					t_sprite_config;

typedef enum e_mode
{
	MODE_3D,
	MODE_2D,
	MODE_HYBRID
}	t_mode;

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
	int				door_count;
	t_door			doors[MAX_DOORS];
	t_img			door_texture;
	unsigned long	frameid;
	t_sprite		*sprites;
	int				sprite_count;
	int				max_sprites;
	t_sprite_config	sprite_configs[8];
	int				sprite_config_count;
	t_ray			*ray;
	t_aa			aa;
}					t_data;

#endif
