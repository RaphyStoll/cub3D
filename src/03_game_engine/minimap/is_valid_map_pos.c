/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_map_pos.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 13:46:37 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 13:46:38 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Check if a map position is valid and within view radius
 *
 * Determines if a map cell is within bounds of the map and
 * within the minimap's view radius.
 *
 * @param data Game data structure
 * @param x X coordinate in map grid
 * @param y Y coordinate in map grid
 * @param view_radius Maximum view radius
 * @return int 1 if valid, 0 if invalid
 */
int	is_valid_map_position(t_data *data, int x, int y, int view_radius)
{
	double	dist;
	double	player_x;
	double	player_y;

	if (x < 0 || y < 0 || y >= data->map.height || !data->map.grid[y])
		return (0);
	if (x >= data->map.width || !data->map.grid[y]
		|| x >= (int)ft_strlen(data->map.grid[y]))
		return (0);
	if (data->map.grid[y][x] != '1' && data->map.grid[y][x] != '0'
		&& data->map.grid[y][x] != 'D' && data->map.grid[y][x] != 'M')
		return (0);
	player_x = floor(data->player.pos_x);
	player_y = floor(data->player.pos_y);
	dist = sqrt(pow(x - player_x, 2) + pow(y - player_y, 2));
	if (dist > view_radius)
		return (0);
	return (1);
}
