/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_utils_2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:30:47 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:31:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_img	*get_wall_texture(t_data *data, t_ray *ray)
{
	t_img	*tex;

	if (ray->hit_type == 'M')
		return (tex = &data->textures.north, tex);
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

double	calculate_wall_x(t_data *data, t_ray *ray)
{
	double	wall_x;
	double	hit_point_x;
	double	hit_point_y;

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

int	calculate_tex_x(t_img *tex, double wall_x)
{
	int	tex_x;

	tex_x = (int)(wall_x * (double)tex->width);
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= tex->width)
		tex_x = tex->width - 1;
	return (tex_x);
}

int	calculate_tex_y(t_img *tex, int y,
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
