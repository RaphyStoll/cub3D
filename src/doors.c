/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:36:07 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:36:07 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	detect_doors(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->map.grid)
		return ;
	
	data->door_count = 0;
	y = 0;
	while (y < data->map.height && data->door_count < MAX_DOORS)
	{
		x = 0;
		while (x < data->map.width && data->door_count < MAX_DOORS)
		{
			if (data->map.grid[y] && x < (int)ft_strlen(data->map.grid[y]))
			{
				if (data->map.grid[y][x] == 'D')
				{
					data->doors[data->door_count].x = x;
					data->doors[data->door_count].y = y;
					data->doors[data->door_count].state = 0;
					data->doors[data->door_count].open_percentage = 0.0;
					data->doors[data->door_count].timer = 0;
					data->doors[data->door_count].door_type = 0;
					data->doors[data->door_count].player_side = 0;
					data->door_count++;
				}
			}
			x++;
		}
		y++;
	}
	if (data->debug_mode)
		printf_debug("Detected %d doors\n", data->door_count);
}
