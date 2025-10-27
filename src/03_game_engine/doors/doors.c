/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:46:40 by blucken           #+#    #+#             */
/*   Updated: 2025/10/27 19:59:55 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "platform.h"
#include <math.h>
#include <stdio.h>

static int	get_door_tex_x(t_img *texture, t_data *data,
			t_ray *ray, int door_index);

void	draw_door(t_data *data, t_ray *ray, int x)
{
	t_img		*texture;
	t_draw_door	d;
	int			door_index;

	texture = &data->door_texture;
	if (!texture || !texture->img)
		return ;
	door_index = door_index_at(data, ray->map_x, ray->map_y);
	if (door_index < 0)
		return ;
	d.tex_x = get_door_tex_x(texture, data, ray, door_index);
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

static int	get_door_tex_x(t_img *texture, t_data *data,
			t_ray *ray, int door_index)
{
	double	wall_x;
	int		tex_x;
	t_door	*door;
	double	open_shift;
	double	open;
	double	movement;
	double	left_limit;
	double	right_limit;
	double	local;
	int		left_panel_width;
	int		right_panel_start;
	double	panel_width;

	if (ray->side == 0)
		wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	door = NULL;
	if (door_index >= 0)
		door = &data->doors[door_index];
	if (door && door->door_type == DOOR_TYPE_DOUBLE_HINGED)
	{
		open = door->open_percentage;
		if (open < 0.0)
			open = 0.0;
		if (open > 1.0)
			open = 1.0;
		movement = open * 0.5;
		left_limit = 0.5 - movement;
		right_limit = 0.5 + movement;
		left_panel_width = texture->width / 2;
		if (left_panel_width <= 0)
			return (0);
		right_panel_start = texture->width - left_panel_width;
		panel_width = (double)left_panel_width;
		if (wall_x <= left_limit)
		{
			local = (wall_x + movement) / 0.5;
			if (local < 0.0)
				local = 0.0;
			if (local > 0.999999)
				local = 0.999999;
			tex_x = (int)(local * panel_width);
			if (tex_x >= left_panel_width)
				tex_x = left_panel_width - 1;
		}
		else if (wall_x >= right_limit)
		{
			local = (wall_x - movement - 0.5) / 0.5;
			if (local < 0.0)
				local = 0.0;
			if (local > 0.999999)
				local = 0.999999;
			tex_x = right_panel_start + (int)(local * panel_width);
			if (tex_x >= texture->width)
				tex_x = texture->width - 1;
		}
		else
		{
			/* should be open gap, but clamp to center pixel as fallback */
			tex_x = texture->width / 2;
		}
		if (tex_x < 0)
			tex_x = 0;
		return (tex_x);
	}
	/* Sliding (single-panel) door: shift texture by opening amount */
	open_shift = 0.0;
	if (door)
		open_shift = door->open_percentage;
	wall_x += open_shift;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * texture->width) % texture->width;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= texture->width)
		tex_x = texture->width - 1;
	return (tex_x);
}
