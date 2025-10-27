/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 17:02:05 by blucken           #+#    #+#             */
/*   Updated: 2025/10/27 20:25:55 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_door_passable(t_data *data, int x, int y)
{
	int	i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == x && data->doors[i].y == y)
			return (data->doors[i].open_percentage >= 0.99);
		i++;
	}
	return (0);
}

int	door_index_at(t_data *data, int map_x, int map_y)
{
	int	i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == map_x && data->doors[i].y == map_y)
			return (i);
		i++;
	}
	return (-1);
}

int	is_door_at(t_data *data, int map_x, int map_y)
{
	return (door_index_at(data, map_x, map_y) >= 0);
}

double	door_clamp_ratio(double value)
{
	if (value < 0.0)
		return (0.0);
	if (value > 1.0)
		return (1.0);
	return (value);
}

int	door_clamp_index(int value, int max)
{
	if (value < 0)
		return (0);
	if (value >= max)
		return (max - 1);
	return (value);
}
