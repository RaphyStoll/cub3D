/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_manager.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:10:52 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:11:53 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	init_enemies_if_needed(t_data *data)
{
	if (data->enemies == NULL)
	{
		printf_debug("Initializing enemies array in add_enemy\n");
		init_enemies(data);
	}
	if (!data->enemies)
	{
		printf_debug("Error: Failed to initialize enemies array\n");
		return (1);
	}
	return (0);
}

static int	check_enemy_limits(t_data *data)
{
	if (data->enemy_count >= data->max_enemies)
	{
		printf_debug("Warning: Maximum number of enemies reached (%d)\n",
			data->max_enemies);
		return (1);
	}
	return (0);
}

static void	set_enemy_properties(t_data *data, int x, int y)
{
	data->enemies[data->enemy_count].pos_x = x + 0.5;
	data->enemies[data->enemy_count].pos_y = y + 0.5;
	data->enemies[data->enemy_count].is_active = 1;
	data->enemies[data->enemy_count].scale = ENEMY_TYPE_NORMAL;
	data->enemies[data->enemy_count].z_offset = ENEMY_Z_OFFSET;
}

int	add_enemy(t_data *data, int x, int y)
{
	if (!data)
	{
		printf_debug("Error: data is NULL in add_enemy\n");
		return (1);
	}
	if (init_enemies_if_needed(data))
		return (1);
	if (check_enemy_limits(data))
		return (1);
	set_enemy_properties(data, x, y);
	data->enemy_count++;
	printf_debug("Added enemy at (%d, %d), total: %d\n",
		x, y, data->enemy_count);
	return (0);
}
