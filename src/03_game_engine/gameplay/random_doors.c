/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   random_doors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:41:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 21:38:53 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	random_doors_opening(t_data *data)
{
	int	door_index;
	int	px;
	int	py;
	int	on_same_tile;

	if (!data || data->door_count <= 0)
		return ;
	px = (int)data->player.pos_x;
	py = (int)data->player.pos_y;
	door_index = 0;
	while (door_index < data->door_count)
	{
		on_same_tile = (px == data->doors[door_index].x
				&& py == data->doors[door_index].y);
		if ((data->rand++ % 1000) == 0 && !on_same_tile)
		{
			if (data->doors[door_index].open_percentage < 0.999)
			{
				play_door_sound(data, false, door_index);
				data->doors[door_index].open_percentage = 1.0;
			}
			else
			{
				play_door_sound(data, true, door_index);
				data->doors[door_index].open_percentage = 0.0;
			}
		}
		door_index++;
	}
}

