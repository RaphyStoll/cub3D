/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_restoration.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 00:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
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
		return;
	
	for (y = 0; y < data->map.height; y++)
	{
		if (!data->map.grid[y])
			continue;
		for (x = 0; x < (int)ft_strlen(data->map.grid[y]); x++)
		{
			if (data->map.grid[y][x] == 'V')
				data->map.grid[y][x] = '0';
		}
	}
}
