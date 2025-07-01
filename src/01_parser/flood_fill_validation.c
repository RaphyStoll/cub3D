/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_validation.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:18:11 by blucken           #+#    #+#             */
/*   Updated: 2025/07/01 11:18:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_flood_fill_bounds(t_data *data, int x, int y);
static int	is_space_at_border(t_data *data, int x, int y);
static int	process_walkable_cell(t_data *data, int x, int y);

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
	if (cell == '0' || cell == 'N' || cell == 'S' || cell == 'E' || \
		cell == 'W' || cell == 'D' || (cell >= '2' && cell <= '9'))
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
	while (first_non_space < line_len && \
		data->map.grid[y][first_non_space] == ' ')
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
	if (flood_fill_validation(data, x + 1, y) != 0 || \
		flood_fill_validation(data, x - 1, y) != 0 || \
		flood_fill_validation(data, x, y + 1) != 0 || \
		flood_fill_validation(data, x, y - 1) != 0)
		return (1);
	return (0);
}
