/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 17:02:05 by blucken           #+#    #+#             */
/*   Updated: 2025/10/27 19:38:38 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_door_passable(t_data *data, int x, int y)
{
	int	i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == x && data->doors[i].y == y)
			return (data->doors[i].open_percentage >= 0.99);
		i++;
	}
	return (0);
}

int	door_index_at(t_data *data, int map_x, int map_y)
{
	int i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == map_x && data->doors[i].y == map_y)
			return (i);
		i++;
	}
	return (-1);
}

void	toggle_door(t_data *data)
{
	int	door_index;
	int	px;
	int	py;
	int	on_same_tile;

	if (is_adjacent_to_door(data, &door_index))
	{
		px = (int)data->player.pos_x;
		py = (int)data->player.pos_y;
		on_same_tile = (px == data->doors[door_index].x
				&& py == data->doors[door_index].y);
		/* Start an open/close animation instead of snapping the percentage */
		if (data->doors[door_index].open_percentage < 0.99)
		{
			/* request opening */
			play_door_sound(data, false, door_index);
			data->doors[door_index].state = DOOR_OPENING;
		}
		else
			if (!on_same_tile)
			{
				/* request closing */
				play_door_sound(data, true, door_index);
				data->doors[door_index].state = DOOR_CLOSING;
			}
	}
}

int	is_door_at(t_data *data, int map_x, int map_y)
{
	return (door_index_at(data, map_x, map_y) >= 0);
}

static float dist_to_door(t_data *data, int door_index)
{
	double x1,x2,y1,y2;

	x1 = data->player.pos_x;
	y1 = data->player.pos_y;
	x2 = data->doors[door_index].x + 0.5;
	y2 = data->doors[door_index].y + 0.5;

	double dist = sqrt(pow(fabs(x1) - fabs(x2), 2) + pow(fabs(y1) - fabs(y2), 2));
	dist = 1 / dist;
	if (dist > 1)
		dist = 1;
	return ((float)dist);
}

void	play_door_sound(t_data *data, bool state, int door_index)
{
	//return ;
	if (state)
	{
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.door_opening,
			.volume = VOLUME_OPENING_DOOR * dist_to_door(data, door_index),
			.is_3d = false,
			.out_src = &data->sounds.src_test});
	}
	else
	{
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.door_closing,
			.volume = VOLUME_CLOSING_DOOR * dist_to_door(data, door_index),
			.is_3d = false,
			.out_src = &data->sounds.src_test});
	}
}
