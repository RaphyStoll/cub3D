/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_texture.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 19:14:43 by blucken           #+#    #+#             */
/*   Updated: 2025/08/26 19:14:43 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	draw_floor_texture(t_data *data)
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
	t_img	*texture;

	texture = &data->textures.floor;
	y = WIN_HEIGHT / 2;
	while (y < WIN_HEIGHT)
	{
		ray_dir_x0 = data->player.dir_x - data->player.plane_x;
		ray_dir_y0 = data->player.dir_y - data->player.plane_y;
		ray_dir_x1 = data->player.dir_x + data->player.plane_x;
		ray_dir_y1 = data->player.dir_y + data->player.plane_y;
		p = y - WIN_HEIGHT / 2;
		pos_z = 0.5 * WIN_HEIGHT;
		row_distance = pos_z / p;
		double floor_step_x = row_distance * (ray_dir_x1 - ray_dir_x0) / WIN_WIDTH;
		double floor_step_y = row_distance * (ray_dir_y1 - ray_dir_y0) / WIN_WIDTH;
		floor_x = data->player.pos_x + row_distance * ray_dir_x0;
		floor_y = data->player.pos_y + row_distance * ray_dir_y0;
		x = 0;
		while (x < WIN_WIDTH)
		{
			tex_x = (int)(texture->width * (floor_x - floor((int)floor_x))) & (texture->width - 1);
			tex_y = (int)(texture->height * (floor_y - floor((int)floor_y))) & (texture->height - 1);
			color = *(unsigned int *)(texture->addr + \
				(tex_y * texture->line_length + tex_x * (texture->bits_per_pixel / 8)));
			my_mlx_pixel_put(&data->img, x, y, color);
			floor_x += floor_step_x;
			floor_y += floor_step_y;
			x++;
		}
		y++;
	}
}
