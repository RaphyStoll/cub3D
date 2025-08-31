/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:30:45 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 17:30:52 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_cell_walkable(char cell)
{
	return (cell == '0' || cell == 'N'
		|| cell == 'S' || cell == 'E'
		||cell == 'W' || cell == 'D'
		|| (cell >= '2' && cell <= '9'));
}

int	process_walkable_cell(t_data *data, int x, int y)
{
	data->map.grid[y][x] = 'V';
	if (flood_fill_validation(data, x + 1, y)
		|| flood_fill_validation(data, x - 1, y)
		|| flood_fill_validation(data, x, y + 1)
		|| flood_fill_validation(data, x, y - 1))
		return (1);
	return (0);
}

int	check_flood_fill_bounds(t_data *data, int x, int y)
{
	if (x < 0 || x >= data->map.width || y < 0 || y >= data->map.height)
		return (1);
	if (!data->map.grid[y])
		return (1);
	if (x >= (int)ft_strlen(data->map.grid[y]))
		return (1);
	return (0);
}

int	is_space_at_border(t_data *data, int x, int y)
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
