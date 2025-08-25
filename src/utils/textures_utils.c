/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 15:26:46 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 13:56:40 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "types.h"
#include "cub3d.h"


void draw_door(t_data *data, t_ray *ray, int x);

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

	if (ray->reflection_count > 0)
	{
		if (ray->final_wall_type == 'M')
		{
			int base_silver = 0x606060;
			int variation = (y % 3) * 8;
			color = base_silver + (variation << 16) + (variation << 8) + variation;
			return (shade_color(color, ray->side));
		}
		else
		{
			tex = get_wall_texture(data, ray);
			tex_x = calculate_tex_x(tex, calculate_wall_x(data, ray));
			tex_y = calculate_tex_y(tex, y, line_height, data->img.height);
			pixel_ptr = tex->addr
				+ (tex_y * tex->line_length)
				+ (tex_x * (tex->bits_per_pixel / 8));
			color = *(unsigned int *)pixel_ptr;
			color = ((color >> 1) & 0x7F7F7F) + ((color >> 2) & 0x3F3F3F);
			return (shade_color(color, ray->side));
		}
	}
	if (ray->hit_type == 'M')
	{
		int base_silver = 0xA0A0A0;
		int variation = (y % 6) * 4;
		color = base_silver + (variation << 16) + (variation << 8) + variation;
		return (shade_color(color, ray->side));
	}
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

	if (ray->hit_type == 'M')
	{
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
	double	hit_point_x, hit_point_y;

	(void)data;
	if (ray->side == 0)
	{
		hit_point_y = ray->ray_start_y + ray->segment_dist * ray->ray_dir_y;
		wall_x = hit_point_y - floor(hit_point_y);
	}
	else
	{
		hit_point_x = ray->ray_start_x + ray->segment_dist * ray->ray_dir_x;
		wall_x = hit_point_x - floor(hit_point_x);
	}
	return (wall_x);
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
