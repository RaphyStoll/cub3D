/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_wall_validation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 15:04:41 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 15:18:44 by blucken          ###   ########.fr       */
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
int validate_map_walls(t_data *data)
{
	int zero_total;
	int zero_visited;
	int x;
	int y;

	printf_debug("=== MAP BEFORE SAVE ===\n");
	print_map_debug(data);
	data->map.backup = backup_map_grid(data);
	if (!data->map.backup)
	return (1);
	if ((!data || !data->map.grid) && check_map_minimum_size(data)
	&& validate_border_rows(data) && validate_border_columns(data))
	return (1);
	zero_total = count_total_zeros(data, &x, &y);
	if (zero_total == 0)
	{
		free_map_backup(data->map.backup, data->map.height);
		return (0);
	}
	zero_visited = 0;
	while (zero_total > 0)
	{
		zero_visited += flood_fill_count(data, x, y);
		zero_total = count_total_zeros(data, &x, &y);
	}
	printf_debug("Map after floodfill\n");
	print_map_debug(data);
	restore_map_after_flood_fill(data, data->map.backup);
	free_map_backup(data->map.backup, data->map.height);
	printf_debug("=== MAP AFTER RESTORE ===\n");
	print_map_debug(data);
	if (zero_visited == 0)
		return (restore_map_after_flood_fill(data, data->map.backup), 0);
	if (zero_total == 0 && zero_visited > 0)
		return (0);
	return (1);
}

static int	check_map_minimum_size(t_data *data)
{
	if (data->map.width < 3 || data->map.height < 3)
	{
		if (data->debug_mode)
			printf_debug("Map too small: %dx%d\n",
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
				return (printf_debug("Invalid top border at \
					(%d,0): '%c'\n", x, cell), 1);
		}
		if (data->map.grid[data->map.height - 1]
			&& x < (int)ft_strlen(data->map.grid[data->map.height - 1]))
		{
			cell = data->map.grid[data->map.height - 1][x];
			if (cell != '1' && cell != ' ')
				return (printf_debug("Invalid bottom border at (%d,%d): '%c'\n",
						x, data->map.height - 1, cell, 1));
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
		while (first_char_pos < line_len
			&& data->map.grid[y][first_char_pos] == ' ')
			first_char_pos++;
		last_char_pos = line_len - 1;
		while (last_char_pos >= 0 && data->map.grid[y][last_char_pos] == ' ')
			last_char_pos--;
		if (first_char_pos < line_len)
		{
			cell = data->map.grid[y][first_char_pos];
			if (cell != '1')
				return (printf_debug("Invalid left border at (%d,%d): '%c'\n",
						first_char_pos, y, cell), 1);
		}
		if (last_char_pos >= 0)
		{
			cell = data->map.grid[y][last_char_pos];
			if (cell != '1')
				return (printf_debug("Invalid right border at (%d,%d): '%c'\n",
						last_char_pos, y, cell), 1);
		}
		y++;
	}
	return (0);
}
