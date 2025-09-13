/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_collision.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 19:15:40 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 11:13:12 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"

static int	is_blocking_cell(t_data *data, int x, int y);

/**
 * @brief Checks if the player's position is valid (not colliding with walls).
 *
 * @param data Pointer to the game data structure.
 * @param x The x-coordinate of the player's position.
 * @param y The y-coordinate of the player's position.
 * @return int 1 if the position is valid, 0 otherwise.
 */
int	is_valid_position(t_data *data, double x, double y)
{
	int		map_x;
	int		map_y;
	double	margin;

	map_x = (int)x;
	map_y = (int)y;
	if (map_x < 0 || map_x >= data->map.width
		|| map_y < 0 || map_y >= data->map.height)
		return (0);
	if (is_blocking_cell(data, map_x, map_y))
		return (0);
	margin = 0.1;
	return (check_margin_collisions(data, x, y, margin));
}

static int	is_blocking_cell(t_data *data, int x, int y)
{
	char	c;

	c = data->map.grid[y][x];
	if (c == '1' || c == 'M')
		return (1);
	if (c == 'D')
		return (!is_door_passable(data, x, y));
	return (0);
}
