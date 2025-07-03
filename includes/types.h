/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/07/03 18:46:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# define MAX_DOORS 50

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
void				*img;
char				*addr;
int					bits_per_pixel;
int					line_length;
int					endian;
int					width;
int					height;
}
t_img;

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
double				pos_x;
double				pos_y;
double				dir_x;
double				dir_y;
double				plane_x;
double				plane_y;
double				movespeed;
double				rotspeed;
}
t_player;

typedef struct s_ray
{
	double			camera_x;
	double			ray_dir_x;
	double			ray_dir_y;
	int				map_x;
	int				map_y;
	double			side_dist_x;
	double			side_dist_y;
	double			delta_dist_x;
	double			delta_dist_y;
	double			perp_wall_dist;
	int				step_x;
	int				step_y;
	int				hit;
	int				side;
	int				line_height;
	int				draw_start;
	int				draw_end;
}					t_ray;
double				camera_x;
double				ray_dir_x;
double				ray_dir_y;
int					map_x;
int					map_y;
double				side_dist_x;
double				side_dist_y;
double				delta_dist_x;
double				delta_dist_y;
double				perp_wall_dist;
int					step_x;
int					step_y;
int					hit;
int					side;
int					line_height;
int					draw_start;
int					draw_end;
}
t_ray;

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
char				**grid;
int					width;
int					height;
char				*north_texture;
char				*south_texture;
char				*west_texture;
char				*east_texture;
char				*floor_texture;
char				*ceiling_texture;
char				*door_texture;
int					floor_color;
int					ceiling_color;
int					has_floor_texture;
int					has_ceiling_texture;
}
t_map;

typedef struct s_textures
{
	t_img			north;
	t_img			south;
	t_img			east;
	t_img			west;
	t_img			floor;
	t_img			ceiling;
}					t_textures;
t_img				north;
t_img				south;
t_img				east;
t_img				west;
t_img				floor;
t_img				ceiling;
}
t_textures;

typedef struct s_debug
{
	unsigned long	memory;
}					t_debug;
}
t_debug;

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
int					x;
int					y;
int					state;
double				open_percentage;
int					timer;
int					door_type;
int					player_side;
}
t_door;

typedef struct s_sprite
{
	double			x;
	double			y;
	int				texture_id;
	double			distance;
	char			*texture_path;
}					t_sprite;
double				x;
double				y;
int					texture_id;
double				distance;
char				*texture_path;
}
t_sprite;

typedef struct s_sprite_config
{
	int				id;
	char			*texture_path;
}					t_sprite_config;
int					id;
char				*texture_path;
}
t_sprite_config;

typedef enum e_mode
{
	MODE_3D,
	MODE_2D,
	MODE_HYBRID
}					t_mode;
typedef enum e_mode
{
	MODE_3D,
	MODE_2D,
	MODE_HYBRID
}					t_mode;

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
	t_sprite_config sprite_configs[8]; // For sprites 2-9
	t_sprite_config sprite_configs[8]; // For sprites 2-9
	int				sprite_config_count;
}					t_data;
}
t_data;

#endif
