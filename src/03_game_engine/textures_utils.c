/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 13:58:34 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 13:59:08 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "types.h"
#include "cub3d.h"

static t_img	*get_wall_texture(t_data *data, t_ray *ray);
static double	calculate_wall_x(t_data *data, t_ray *ray);
static int		calculate_tex_x(t_img *tex, double wall_x);
static int		calculate_tex_y(t_img *tex, int y, int line_height,
					int screen_height);

int	select_wall_color(t_data *data, t_ray *ray, int y, int line_height)
{
	t_img	*tex;
	int		tex_x;
	int		tex_y;
	char	*pixel_ptr;
	int		color;

	// Si le rayon a traversé des miroirs, on affiche ce qui est réellement vu
	if (ray->reflection_count > 0)
	{
		// Le rayon a été réfléchi, on affiche le mur final avec un effet de réflexion
		if (ray->final_wall_type == 'M')
		{
			// Si on finit sur un miroir après réflexions, apparence métallique
			int base_silver = 0x606060;
			int variation = (y % 3) * 8;
			color = base_silver + (variation << 16) + (variation << 8) + variation;
			return (shade_color(color, ray->side));
		}
		else
		{
			// Mur normal vu par réflexion - légèrement assombri
			tex = get_wall_texture(data, ray);
			tex_x = calculate_tex_x(tex, calculate_wall_x(data, ray));
			tex_y = calculate_tex_y(tex, y, line_height, data->img.height);
			pixel_ptr = tex->addr
				+ (tex_y * tex->line_length)
				+ (tex_x * (tex->bits_per_pixel / 8));
			color = *(unsigned int *)pixel_ptr;
			// Assombrir légèrement pour indiquer la réflexion
			color = ((color >> 1) & 0x7F7F7F) + ((color >> 2) & 0x3F3F3F);
			return (shade_color(color, ray->side));
		}
	}
	
	// Miroir sans réflexion : apparence métallique
	if (ray->hit_type == 'M')
	{
		int base_silver = 0xA0A0A0;
		int variation = (y % 6) * 4;
		color = base_silver + (variation << 16) + (variation << 8) + variation;
		return (shade_color(color, ray->side));
	}
	
	// Mur normal
	tex = get_wall_texture(data, ray);
	tex_x = calculate_tex_x(tex, calculate_wall_x(data, ray));
	tex_y = calculate_tex_y(tex, y, line_height, data->img.height);
	pixel_ptr = tex->addr
		+ (tex_y * tex->line_length)
		+ (tex_x * (tex->bits_per_pixel / 8));
	color = *(unsigned int *)pixel_ptr;
	return (shade_color(color, ray->side));
}

static t_img	*get_wall_texture(t_data *data, t_ray *ray)
{
	t_img	*tex;

	// If it's a mirror, use a special mirror texture (for now, use a specific wall texture)
	if (ray->hit_type == 'M')
	{
		// For mirrors, we could use a reflective texture or a silver/metallic one
		// For now, let's use the north texture but we'll modify it later
		tex = &data->textures.north;
		return (tex);
	}

	if (ray->side == 0)
	{
		if (ray->ray_dir_x < 0)
			tex = &data->textures.west;
		else
			tex = &data->textures.east;
	}
	else
	{
		if (ray->ray_dir_y < 0)
			tex = &data->textures.north;
		else
			tex = &data->textures.south;
	}
	return (tex);
}

static double	calculate_wall_x(t_data *data, t_ray *ray)
{
	double	wall_x;

	(void)data; // Unused parameter
	
	if (ray->side == 0)
		wall_x = ray->ray_start_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = ray->ray_start_x + ray->perp_wall_dist * ray->ray_dir_x;
	return (wall_x - floor(wall_x));
}

static int	calculate_tex_x(t_img *tex, double wall_x)
{
	int	tex_x;

	tex_x = (int)(wall_x * (double)tex->width);
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= tex->width)
		tex_x = tex->width - 1;
	return (tex_x);
}

static int	calculate_tex_y(t_img *tex, int y,
		int line_height, int screen_height)
{
	int	tex_y;

	tex_y = (int)(((double)(y - (screen_height - line_height) / 2)
				/ (double)line_height) * tex->height);
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= tex->height)
		tex_y = tex->height - 1;
	return (tex_y);
}
