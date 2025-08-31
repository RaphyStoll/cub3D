/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:48:17 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:52:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	add_door(t_data *data, int x, int y, int door_type);
static void	process_cell(t_data *data, int x, int y);
static int	scan_map_for_doors(t_data *data);

int	detect_doors(t_data *data)
{
	if (!data || !data->map.grid)
		return (1);
	if (data->debug_mode)
		printf_debug("Detecting doors in map...\n");
	if (scan_map_for_doors(data))
		return (1);
	if (data->debug_mode)
		printf_debug("Found %d doors in map\n", data->door_count);
	return (0);
}

static void	add_door(t_data *data, int x, int y, int door_type)
{
	const char	*type_str;

	if (data->door_count >= MAX_DOORS)
	{
		ft_dprintf(2, "[ERROR] Too many doors in map! Max allowed: %d\n",
			MAX_DOORS);
		return ;
	}
	data->doors[data->door_count].x = x;
	data->doors[data->door_count].y = y;
	data->doors[data->door_count].door_type = door_type;
	data->door_count++;
	if (data->debug_mode)
	{
		type_str = "Unknown door";
		if (door_type == DEFAULT_DOOR_TYPE)
			type_str = "Door";
		else if (door_type == DOOR_TYPE_DOUBLE_HINGED)
			type_str = "Double-hinged door";
		else if (door_type == DOOR_TYPE_SLIDING)
			type_str = "Sliding door";
		printf_debug("%s found at (%d, %d)\n", type_str, x, y);
	}
}

static void	process_cell(t_data *data, int x, int y)
{
	if (data->map.grid[y][x] == 'D')
		add_door(data, x, y, DEFAULT_DOOR_TYPE);
	else if (data->map.grid[y][x] == 'H')
	{
		add_door(data, x, y, DOOR_TYPE_DOUBLE_HINGED);
		data->map.grid[y][x] = 'D';
	}
	else if (data->map.grid[y][x] == 'S')
	{
		add_door(data, x, y, DOOR_TYPE_SLIDING);
		data->map.grid[y][x] = 'D';
	}
}

static int	scan_map_for_doors(t_data *data)
{
	int	x;
	int	y;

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
				ft_dprintf(2, "[ERROR] Too many doors \
					in map! Max allowed: %d\n", MAX_DOORS);
				return (1);
			}
			process_cell(data, x, y);
			x++;
		}
		y++;
	}
	return (0);
}
