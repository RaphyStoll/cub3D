/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:46:40 by blucken           #+#    #+#             */
/*   Updated: 2025/11/26 18:35:25 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "platform.h"
#include <math.h>
#include <stdlib.h>

static int	double_door_tex_x(t_img *texture, double wall_x, t_door *door)
{
	struct s_double_tex	ctx;
	double				local;
	int					index;

	ctx.left_width = texture->width / 2;
	if (ctx.left_width <= 0)
		return (0);
	ctx.right_start = texture->width - ctx.left_width;
	ctx.movement = door_clamp_ratio(door->open_percentage) * 0.5;
	ctx.left_limit = 0.5 - ctx.movement;
	ctx.right_limit = 0.5 + ctx.movement;
	if (wall_x <= ctx.left_limit)
	{
		local = door_clamp_ratio((wall_x + ctx.movement) * 2.0);
		index = (int)(local * (double)ctx.left_width);
		return (door_clamp_index(index, ctx.left_width));
	}
	if (wall_x >= ctx.right_limit)
	{
		local = door_clamp_ratio((wall_x - ctx.movement - 0.5) * 2.0);
		index = ctx.right_start + (int)(local * (double)ctx.left_width);
		return (door_clamp_index(index, texture->width));
	}
	return (door_clamp_index(texture->width / 2, texture->width));
}

static int	get_door_tex_x(t_img *texture, t_data *data,
			t_ray *ray, int door_index)
{
	double	wall_x;
	t_door	*door;
	int		tex;

	if (ray->side == 0)
		wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	door = NULL;
	if (door_index >= 0)
		door = &data->doors[door_index];
	if (door && door->door_type == DOOR_TYPE_DOUBLE_HINGED)
		return (double_door_tex_x(texture, wall_x, door));
	if (door)
		wall_x += door_clamp_ratio(door->open_percentage);
	wall_x -= floor(wall_x);
	tex = (int)(wall_x * texture->width) % texture->width;
	return (door_clamp_index(tex, texture->width));
}

static int	door_tex_y(t_ray *ray, t_img *texture, int y)
{
	double	scaled;
	int		tex_y;

	scaled = y - WIN_HEIGHT / 2 + ray->line_height / 2;
	scaled *= (double)texture->height / ray->line_height;
	tex_y = (int)scaled;
	if (tex_y < 0)
		return (0);
	if (tex_y >= texture->height)
		return (texture->height - 1);
	return (tex_y);
}

void	draw_door(t_data *data, t_ray *ray, int x)
{
	t_img		*texture;
	t_draw_door	d;
	int			index;
	int			offset;

	texture = &data->door_texture;
	if (!texture || !texture->img)
		return ;
	index = door_index_at(data, ray->map_x, ray->map_y);
	if (index < 0)
		return ;
	d.tex_x = get_door_tex_x(texture, data, ray, index);
	d.y = ray->draw_start;
	while (d.y < ray->draw_end)
	{
		d.tex_y = door_tex_y(ray, texture, d.y);
		offset = d.tex_y * texture->line_length;
		offset += d.tex_x * (texture->bits_per_pixel / 8);
		d.color = *(unsigned int *)(texture->addr + offset);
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
		if ((player_x == data->doors[i].x)
			&& (player_y == data->doors[i].y))
			return (0);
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
