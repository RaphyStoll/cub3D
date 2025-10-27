/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:46:40 by blucken           #+#    #+#             */
/*   Updated: 2025/10/27 19:18:57 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "platform.h"
#include <math.h>
#include <stdio.h>

static int	find_door_index(t_data *data, t_ray *ray);
static int	get_door_tex_x(t_img *texture, t_data *data, t_ray *ray);

void	draw_door(t_data *data, t_ray *ray, int x)
{
	t_img		*texture;
	t_draw_door	d;

	texture = &data->door_texture;
	if (!texture || !texture->img)
		return ;
	if (find_door_index(data, ray) < 0)
		return ;
	d.tex_x = get_door_tex_x(texture, data, ray);
	d.y = ray->draw_start;
	while (d.y < ray->draw_end)
	{
		d.tex_y = (int)((d.y - WIN_HEIGHT / 2 + ray->line_height / 2)
				* texture->height / ray->line_height);
		if (d.tex_y < 0)
			d.tex_y = 0;
		if (d.tex_y >= texture->height)
			d.tex_y = texture->height - 1;
		d.color = *(unsigned int *)(texture->addr
				+ (d.tex_y * texture->line_length
					+ d.tex_x * (texture->bits_per_pixel / 8)));
		if ((d.color & 0x00FFFFFF) != 0)
			put_pixel(&data->img, x, d.y, d.color);
		d.y++;
	}
}

int	is_adjacent_to_door(t_data *data, int *door_index)
{
	int	i;
	int	player_x;
	int	player_y;

	i = 0;
	player_x = (int)data->player.pos_x;
	player_y = (int)data->player.pos_y;
	while (i < data->door_count)
	{
		if ((abs(player_x - data->doors[i].x) <= 1)
			&& (abs(player_y - data->doors[i].y) <= 1))
		{
			*door_index = i;
			return (1);
		}
		i++;
	}
	return (0);
}

static int	find_door_index(t_data *data, t_ray *ray)
{
	int	i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == ray->map_x && data->doors[i].y == ray->map_y)
			return (i);
		i++;
	}
	return (-1);
}

static int	get_door_tex_x(t_img *texture, t_data *data, t_ray *ray)
{
	double	wall_x;
	int		tex_x;
	int     door_index;
	double  open_shift;

	if (ray->side == 0)
		wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	/* If this is a door cell, shift the sampled X by its open percentage so
	   the texture appears to slide when opening. We shift up to half a tile. */
	door_index = find_door_index(data, ray);
	open_shift = 0.0;
	if (door_index >= 0)
		open_shift = data->doors[door_index].open_percentage * 0.5;
	wall_x += open_shift;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * texture->width) % texture->width;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= texture->width)
		tex_x = texture->width - 1;
	return (tex_x);
}
