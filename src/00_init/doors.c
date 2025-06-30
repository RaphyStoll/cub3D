/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 13:11:58 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:38:51 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	add_door_at_position(t_data *data, int x, int y)
{
	ft_memset(&data->doors[data->door_count], 0, sizeof(t_door));
	data->doors[data->door_count].x = x;
	data->doors[data->door_count].y = y;
	data->door_count++;
}

static void	scan_row_for_doors(t_data *data, int y)
{
	int	x;

	x = 0;
	while (x < data->map.width && data->door_count < MAX_DOORS)
	{
		if (data->map.grid[y] && x < (int)ft_strlen(data->map.grid[y]))
		{
			if (data->map.grid[y][x] == 'D')
				add_door_at_position(data, x, y);
		}
		x++;
	}
}

void	detect_doors(t_data *data)
{
	int	y;

	if (!data || !data->map.grid)
		return ;
	data->door_count = 0;
	y = 0;
	while (y < data->map.height && data->door_count < MAX_DOORS)
	{
		scan_row_for_doors(data, y);
		y++;
	}
	if (data->debug_mode)
		printf_debug("Detected %d doors\n", data->door_count);
}
