/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_restoration.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:36:08 by blucken           #+#    #+#             */
/*   Updated: 2025/07/01 11:36:11 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Restores the map after flood fill validation by replacing 'V' with '0'
 * @param data Game data structure
 */
void	restore_map_after_flood_fill(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->map.grid)
		return ;
	y = 0;
	while (y < data->map.height)
	{
		if (!data->map.grid[y])
		{
			y++;
			continue ;
		}
		x = 0;
		while (x < (int)ft_strlen(data->map.grid[y]))
		{
			if (data->map.grid[y][x] == 'V')
				data->map.grid[y][x] = '0';
			x++;
		}
		y++;
	}
}
