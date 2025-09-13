/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_collision_helper.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 11:12:56 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 11:19:41 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_corner_collision(t_data *data, int check_x, int check_y);
static int	is_within_bounds(t_data *data, int x, int y);
static int	is_wall_cell(t_data *data, int x, int y);
static int	is_blocking_cell(t_data *data, int x, int y);

int	check_margin_collisions(t_data *data, double x,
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
	char	c;

	c = data->map.grid[y][x];
	if (c == '1' || c == 'M')
		return (1);
	if (c == 'D')
		return (!is_door_passable(data, x, y));
	return (0);
}
