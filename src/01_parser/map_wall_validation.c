/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_wall_validation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 11:20:22 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:27:10 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_map_minimum_size(t_data *data);
static int	validate_border_rows(t_data *data);
static int	validate_border_columns(t_data *data);

/**
 * @brief Validates the walls of the map using flood fill algorithm
 * @param data Game data structure
 * @return 0 if valid, 1 if invalid
 */
int	validate_map_walls(t_data *data)
{
	int	result;
	int	player_x;
	int	player_y;

	if (!data || !data->map.grid)
		return (1);
	if (check_map_minimum_size(data) != 0)
		return (1);
	if (validate_border_rows(data) != 0)
		return (1);
	if (validate_border_columns(data) != 0)
		return (1);
	player_x = (int)data->player.pos_x;
	player_y = (int)data->player.pos_y;
	result = flood_fill_validation(data, player_x, player_y);
	restore_map_after_flood_fill(data);
	if (result != 0 && data->debug_mode)
		printf_debug("Flood fill validation failed -\
			 map not properly enclosed\n");
	return (result);
}

static int	check_map_minimum_size(t_data *data)
{
	if (data->map.width < 3 || data->map.height < 3)
	{
		if (data->debug_mode)
			printf_debug("Map too small: %dx%d\n", \
				data->map.width, data->map.height);
		return (1);
	}
	return (0);
}

static int	validate_border_rows(t_data *data)
{
	int		x;
	char	cell;

	x = 0;
	while (x < data->map.width)
	{
		if (data->map.grid[0] && x < (int)ft_strlen(data->map.grid[0]))
		{
			cell = data->map.grid[0][x];
			if (cell != '1' && cell != ' ')
			{
				if (data->debug_mode)
					printf_debug("Invalid top border at \
						(%d,0): '%c'\n", x, cell);
				return (1);
			}
		}
		if (data->map.grid[data->map.height - 1] && \
			x < (int)ft_strlen(data->map.grid[data->map.height - 1]))
		{
			cell = data->map.grid[data->map.height - 1][x];
			if (cell != '1' && cell != ' ')
			{
				if (data->debug_mode)
					printf_debug("Invalid bottom border at (%d,%d): '%c'\n", 
						x, data->map.height - 1, cell);
				return (1);
			}
		}
		x++;
	}
	return (0);
}

static int	validate_border_columns(t_data *data)
{
	int		y;
	int		line_len;
	int		first_char_pos;
	int		last_char_pos;
	char	cell;

	y = 0;
	while (y < data->map.height)
	{
		if (!data->map.grid[y])
		{
			y++;
			continue ;
		}
		line_len = ft_strlen(data->map.grid[y]);
		if (line_len == 0)
		{
			y++;
			continue ;
		}
		first_char_pos = 0;
		while (first_char_pos < line_len && \
			data->map.grid[y][first_char_pos] == ' ')
			first_char_pos++;
		last_char_pos = line_len - 1;
		while (last_char_pos >= 0 && data->map.grid[y][last_char_pos] == ' ')
			last_char_pos--;
		if (first_char_pos < line_len)
		{
			cell = data->map.grid[y][first_char_pos];
			if (cell != '1')
			{
				if (data->debug_mode)
					printf_debug("Invalid left border at (%d,%d): '%c'\n", 
						first_char_pos, y, cell);
				return (1);
			}
		}
		if (last_char_pos >= 0)
		{
			cell = data->map.grid[y][last_char_pos];
			if (cell != '1')
			{
				if (data->debug_mode)
					printf_debug("Invalid right border at (%d,%d): '%c'\n", 
						last_char_pos, y, cell);
				return (1);
			}
		}
		y++;
	}
	return (0);
}
