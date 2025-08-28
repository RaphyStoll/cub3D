/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_collision.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 19:15:40 by blucken           #+#    #+#             */
/*   Updated: 2025/08/27 18:30:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"

static int	check_margin_collisions(t_data *data, double x,
				double y, double margin);
static int	check_corner_collision(t_data *data, int check_x, int check_y);
static int	is_within_bounds(t_data *data, int x, int y);
static int	is_wall_cell(t_data *data, int x, int y);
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

static int	check_margin_collisions(t_data *data, double x,
			double y, double margin)
{
	int	check_x1;
	int	check_x2;
	int	check_y1;
	int	check_y2;

	check_x1 = (int)(x - margin);
	check_x2 = (int)(x + margin);
	check_y1 = (int)(y - margin);
	check_y2 = (int)(y + margin);
	if (!check_corner_collision(data, check_x1, check_y1))
		return (0);
	if (!check_corner_collision(data, check_x2, check_y1))
		return (0);
	if (!check_corner_collision(data, check_x1, check_y2))
		return (0);
	if (!check_corner_collision(data, check_x2, check_y2))
		return (0);
	return (1);
}

static int	check_corner_collision(t_data *data, int check_x, int check_y)
{
	if (!is_within_bounds(data, check_x, check_y))
		return (1);
	if (is_wall_cell(data, check_x, check_y))
		return (0);
	return (1);
}

static int	is_within_bounds(t_data *data, int x, int y)
{
	return (x >= 0 && x < data->map.width && y >= 0 && y < data->map.height);
}

static int	is_wall_cell(t_data *data, int x, int y)
{
	return (is_blocking_cell(data, x, y));
}

static int	is_blocking_cell(t_data *data, int x, int y)
{
	char c;

	c = data->map.grid[y][x];
	if (c == '1' || c == 'M')
		return (1);
	if (c == 'D')
		return (!is_door_passable(data, x, y));
	return (0);
}
