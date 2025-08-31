/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_validation.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:31:02 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 17:32:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

int	count_total_zeros(t_data *data, int *out_x, int *out_y, int count)
{
	t_zero_cnt	z;

	z.y = -1;
	*out_x = -1;
	*out_y = -1;
	while (++z.y < data->map.height)
	{
		if (data->map.grid[z.y])
		{
			z.x = -1;
			while (++z.x < (int)ft_strlen(data->map.grid[z.y]))
			{
				if (data->map.grid[z.y][z.x] == '0')
				{
					if (*out_x == -1 && *out_y == -1)
					{
						*out_x = z.x;
						*out_y = z.y;
					}
					count++;
				}
			}
		}
	}
	return (count);
}

int	flood_fill_count(t_data *data, int x, int y)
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
