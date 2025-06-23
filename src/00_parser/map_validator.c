/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validator.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:47:53 by blucken           #+#    #+#             */
/*   Updated: 2025/06/23 14:47:59 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "parser.h"
#include "ft_debug.h"

static int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || \
			c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

static int	is_in_bounds(int y, int x, int height, int width)
{
	return (y >= 0 && y < height && x >= 0 && x < width);
}

static int	is_enclosed_spot(char **map, int y, int x, int h, int w)
{
	if (!is_in_bounds(y - 1, x, h, w) || map[y - 1][x] == ' ' ||
		!is_in_bounds(y + 1, x, h, w) || map[y + 1][x] == ' ' ||
		!is_in_bounds(y, x - 1, h, w) || map[y][x - 1] == ' ' ||
		!is_in_bounds(y, x + 1, h, w) || map[y][x + 1] == ' ' ||
		!is_in_bounds(y - 1, x - 1, h, w) || map[y - 1][x - 1] == ' ' ||
		!is_in_bounds(y - 1, x + 1, h, w) || map[y - 1][x + 1] == ' ' ||
		!is_in_bounds(y + 1, x - 1, h, w) || map[y + 1][x - 1] == ' ' ||
		!is_in_bounds(y + 1, x + 1, h, w) || map[y + 1][x + 1] == ' ')
	{
		printf_debug("Map not enclosed at position (%d, %d)\n", x, y);
		return (0);
	}
	return (1);
}

int	check_borders(char **map, int height, int width)
{
	int	x;
	int	y;

	printf_debug("Checking map borders\n");
	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (map[y][x] == '0' || map[y][x] == 'N' || map[y][x] == 'S' || \
				map[y][x] == 'E' || map[y][x] == 'W')
			{
				if (!is_enclosed_spot(map, y, x, height, width))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

int	check_player_position(char **map, t_map_data *data)
{
	int	x;
	int	y;
	int	player_found;

	printf_debug("Checking player position\n");
	player_found = 0;
	y = 0;
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			if (map[y][x] == 'N' || map[y][x] == 'S' || \
				map[y][x] == 'E' || map[y][x] == 'W')
			{
				if (player_found)
				{
					printf_debug("Multiple player positions found\n");
					return (0);
				}
				data->player_x = x;
				data->player_y = y;
				data->player_dir = map[y][x];
				player_found = 1;
			}
			x++;
		}
		y++;
	}
	if (!player_found)
	{
		printf_debug("No player position found\n");
		return (0);
	}
	return (1);
}

int	validate_map(char **map, t_map_data *data)
{
	int	x;
	int	y;

	printf_debug("Validating map with dimensions: %dx%d\n", data->width, 
		data->height);
	y = 0;
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			if (!is_valid_map_char(map[y][x]))
			{
				printf_debug("Invalid character '%c' at position (%d, %d)\n", 
					map[y][x], x, y);
				return (0);
			}
			x++;
		}
		y++;
	}
	if (!check_borders(map, data->height, data->width))
		return (0);
	if (!check_player_position(map, data))
		return (0);
	return (1);
}
