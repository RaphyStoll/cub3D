/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 19:59:46 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 11:07:42 by raphalme         ###   ########.fr       */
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
		if (data->doors[door_index].open_percentage < 0.99)
			data->doors[door_index].open_percentage = 1.0;
		else
			if (!on_same_tile)
				data->doors[door_index].open_percentage = 0.0;
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.door_opening,
			.volume = VOLUME_OPENING_DOOR,
			.is_3d = false,
			.out_src = NULL});
	}
}

int	is_door_at(t_data *data, int map_x, int map_y)
{
	int	i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == map_x && data->doors[i].y == map_y)
			return (1);
		i++;
	}
	return (0);
}
