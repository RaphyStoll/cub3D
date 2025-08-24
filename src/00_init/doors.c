/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 13:56:29 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 13:56:37 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// static void	add_door_at_position(t_data *data, int x, int y)
// {
// 	ft_memset(&data->doors[data->door_count], 0, sizeof(t_door));
// 	data->doors[data->door_count].x = x;
// 	data->doors[data->door_count].y = y;
// 	data->door_count++;
// }

// static void	scan_row_for_doors(t_data *data, int y)
// {
// 	int	x;

// 	x = 0;
// 	while (x < data->map.width && data->door_count < MAX_DOORS)
// 	{
// 		if (data->map.grid[y] && x < (int)ft_strlen(data->map.grid[y]))
// 		{
// 			if (data->map.grid[y][x] == 'D')
// 				add_door_at_position(data, x, y);
// 		}
// 		x++;
// 	}
// }

int	detect_doors(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->map.grid)
		return (1);
	if (data->debug_mode)
		printf("Detecting doors in map...\n");
	y = 0;
	while (y < data->map.height)
	{
		if (!data->map.grid[y])
		{
			y++;
			continue ;
		}
		x = 0;
		while (data->map.grid[y][x])
		{
			if (data->door_count >= MAX_DOORS)
			{
				fprintf(stderr, "[ERROR] Too many doors in map! Max allowed: %d\n", MAX_DOORS);
				return (1);
			}
			if (data->map.grid[y][x] == 'D')
			{
				data->doors[data->door_count].x = x;
				data->doors[data->door_count].y = y;
				data->doors[data->door_count].door_type = DEFAULT_DOOR_TYPE;
				data->door_count++;
				if (data->debug_mode)
					printf("Door found at (%d, %d)\n", x, y);
			}
			else if (data->map.grid[y][x] == 'H')
			{
				data->doors[data->door_count].x = x;
				data->doors[data->door_count].y = y;
				data->doors[data->door_count].door_type = DOOR_TYPE_DOUBLE_HINGED;
				data->door_count++;
				data->map.grid[y][x] = 'D';
				if (data->debug_mode)
					printf("Double-hinged door found at (%d, %d)\n", x, y);
			}
			else if (data->map.grid[y][x] == 'S')
			{
				data->doors[data->door_count].x = x;
				data->doors[data->door_count].y = y;
				data->doors[data->door_count].door_type = DOOR_TYPE_SLIDING;
				data->door_count++;
				data->map.grid[y][x] = 'D';
				if (data->debug_mode)
					printf("Sliding door found at (%d, %d)\n", x, y);
			}
			x++;
		}
		y++;
	}
	if (data->debug_mode)
		printf("Found %d doors in map\n", data->door_count);
	return (0);
}
