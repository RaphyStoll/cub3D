/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_walkable.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:46:48 by blucken           #+#    #+#             */
/*   Updated: 2025/08/27 17:49:52 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_in_bounds_local(t_data *data, int x, int y);

int	is_walkable_for_enemy(t_data *data, int x, int y)
{
	char	c;

	if (!is_in_bounds_local(data, x, y))
		return (0);
	c = data->map.grid[y][x];
	if (c == '1')
		return (0);
	if (c == 'D')
		return (is_door_passable(data, x, y));
	return (1);
}

static int	is_in_bounds_local(t_data *data, int x, int y)
{
	if (x < 0 || y < 0)
		return (0);
	if (y >= data->map.height)
		return (0);
	if (!data->map.grid[y])
		return (0);
	if (x >= (int)ft_strlen(data->map.grid[y]))
		return (0);
	return (1);
}
