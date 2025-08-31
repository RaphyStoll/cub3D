/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_validation.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:04:58 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 16:05:04 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_flood_fill_bounds(t_data *data, int x, int y);
static int	is_space_at_border(t_data *data, int x, int y);
static int	process_walkable_cell(t_data *data, int x, int y);
static int	is_cell_walkable(char cell);

/**
 * @brief Performs flood fill validation on the map
 * @param data Game data structure
 * @param x X coordinate to start flood fill
 * @param y Y coordinate to start flood fill
 * @return 0 if valid, 1 if invalid
 */
int	flood_fill_validation(t_data *data, int x, int y)
{
	char	cell;

	if (check_flood_fill_bounds(data, x, y))
		return (1);
	cell = data->map.grid[y][x];
	if (cell == '1' || cell == 'V')
		return (0);
	if (cell == ' ')
		return (is_space_at_border(data, x, y));
	if (x == 0 && cell == '0')
		return (1);
	if (cell == '0' || cell == 'N' || cell == 'S' || cell == 'E'
		|| cell == 'W' || cell == 'D' || cell == 'S' || cell == 'H'
		|| (cell >= '2' && cell <= '9'))
		return (process_walkable_cell(data, x, y));
	return (0);
}

static int	check_flood_fill_bounds(t_data *data, int x, int y)
{
	if (x < 0 || x >= data->map.width || y < 0 || y >= data->map.height)
		return (1);
	if (!data->map.grid[y])
		return (1);
	if (x >= (int)ft_strlen(data->map.grid[y]))
		return (1);
	return (0);
}

static int	is_space_at_border(t_data *data, int x, int y)
{
	int	line_len;
	int	first_non_space;
	int	last_non_space;

	if (y == 0 || y == data->map.height - 1)
		return (1);
	line_len = ft_strlen(data->map.grid[y]);
	first_non_space = 0;
	last_non_space = line_len - 1;
	while (first_non_space < line_len
		&& data->map.grid[y][first_non_space] == ' ')
		first_non_space++;
	while (last_non_space >= 0 && data->map.grid[y][last_non_space] == ' ')
		last_non_space--;
	if (x < first_non_space || x > last_non_space)
		return (1);
	return (0);
}

static int	process_walkable_cell(t_data *data, int x, int y)
{
	data->map.grid[y][x] = 'V';
	if (flood_fill_validation(data, x + 1, y)
		|| flood_fill_validation(data, x - 1, y)
		|| flood_fill_validation(data, x, y + 1)
		|| flood_fill_validation(data, x, y - 1))
		return (1);
	return (0);
}

int	count_total_zeros(t_data *data, int *out_x, int *out_y)
{
	int	x;
	int	y;
	int	count;

	y = 0;
	count = 0;
	*out_x = -1;
	*out_y = -1;
	while (y < data->map.height)
	{
		if (data->map.grid[y])
		{
			x = 0;
			while (x < (int)ft_strlen(data->map.grid[y]))
			{
				if (data->map.grid[y][x] == '0')
				{
					if (*out_x == -1 && *out_y == -1)
					{
						*out_x = x;
						*out_y = y;
					}
					count++;
				}
				x++;
			}
		}
		y++;
	}
	return (count);
}

int flood_fill_count(t_data *data, int x, int y)
{
	int		count;
	char	cell;

	if (check_flood_fill_bounds(data, x, y))
		return (0);
	cell = data->map.grid[y][x];
	if (cell == '1' || cell == 'V')
		return (0);
	if (cell == ' ')
		return (0);
	if (is_cell_walkable(cell))
	{
		data->map.grid[y][x] = 'V';
		count = 1;
		count += flood_fill_count(data, x + 1, y);
		count += flood_fill_count(data, x - 1, y);
		count += flood_fill_count(data, x, y + 1);
		count += flood_fill_count(data, x, y - 1);
		return (count);
	}
	return (0);
}

static int is_cell_walkable(char cell)
{
	return (cell == '0' || cell == 'N'
		|| cell == 'S' || cell == 'E'
		||cell == 'W' || cell == 'D'
		|| (cell >= '2' && cell <= '9'));
}
