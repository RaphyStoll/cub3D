/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   random_doors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:41:15 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:50:14 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	random_doors_opening(t_data *data)
{
	t_rdm_door	r;

	if (!data || data->door_count <= 0)
		return ;
	r.px = (int)data->player.pos_x;
	r.door_index = 0;
	while (r.door_index < data->door_count)
	{
		r.on_same_tile = (r.px == data->doors[r.door_index].x
				&& (int)data->player.pos_y == data->doors[r.door_index].y);
		if ((data->rand++ % 1000) == 0 && !r.on_same_tile)
		{
			if (data->doors[r.door_index].open_percentage < 0.999)
			{
				play_door_sound(data, false, r.door_index);
				data->doors[r.door_index].open_percentage = 1.0;
			}
			else
			{
				play_door_sound(data, true, r.door_index);
				data->doors[r.door_index].open_percentage = 0.0;
			}
		}
		r.door_index++;
	}
}
