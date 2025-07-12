/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:09:26 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 19:14:57 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# define MAX_DOORS 50


typedef struct s_bounds
{
	int min_x;
	int max_x;
	int min_y;
	int max_y;
	int i;
	int j;
}	t_bounds;
typedef struct s_point
{
	double x;
	double y;
}	t_point;

typedef struct s_triangle
{
	t_point a;
	t_point b;
	t_point c;
}	t_triangle;

typedef struct s_triangle_params
{
	int center_x;
	int center_y;
	double angle;
	int triangle_height;
	int triangle_base;
}	t_triangle_params;

typedef struct s_fade
{
	int		center_x;
	int		center_y;
	double	max_dist;
	double	fade_ratio;
	double	fade_start;
}	t_fade;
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
}	t_keys;

typedef struct s_img
{
	void			*img;
	char			*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	int				width;
	int				height;
}	t_img;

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
}	t_player;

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
	double			side_dist_x;	// dist de la cam à la prochaine grille verticale
	double			side_dist_y;	// dist de la cam à la prochaine grille horizontale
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
} t_ray;

typedef struct s_cell_params
{
	int		color;
	double	radius;
	double	cell_dist;
	int		view_radius;
}	t_cell_params;

/**
 * @brief Parameters for door drawing
 */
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
}	t_map;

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

typedef struct s_rect
{
	double	min_x;
	double	min_y;
	double	max_x;
	double	max_y;
}	t_rect;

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
	int				minimap_enabled;
	t_img			minimap_img;
}					t_data;

#endif
