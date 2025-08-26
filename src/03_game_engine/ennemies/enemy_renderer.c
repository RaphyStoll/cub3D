/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_renderer.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:54:38 by blucken           #+#    #+#             */
/*   Updated: 2025/08/26 18:54:41 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	process_enemy_movement(t_data *data, int i)
{
	// Deprecated oscillation; movement handled once per frame in draw_enemies
	(void)data;
	(void)i;
}

static void	calculate_enemy_positions(t_data *data)
{
	int		i;
	double	dx;
	double	dy;

	i = 0;
	while (i < data->enemy_count)
	{
		process_enemy_movement(data, i);
		if (data->enemies[i].is_active)
		{
			dx = data->enemies[i].pos_x - data->player.pos_x;
			dy = data->enemies[i].pos_y - data->player.pos_y;
			data->enemies[i].distance = sqrt(dx * dx + dy * dy);
			data->enemies[i].angle = atan2(dy, dx)
				- atan2(data->player.dir_y, data->player.dir_x);
			while (data->enemies[i].angle > M_PI)
				data->enemies[i].angle -= 2 * M_PI;
			while (data->enemies[i].angle < -M_PI)
				data->enemies[i].angle += 2 * M_PI;
		}
		i++;
	}
}

static void	sort_enemies_by_distance(t_data *data)
{
	int		i;
	int		j;
	t_enemy	temp;

	i = 1;
	while (i < data->enemy_count)
	{
		temp = data->enemies[i];
		j = i - 1;
		while (j >= 0 && data->enemies[j].distance < temp.distance)
		{
			data->enemies[j + 1] = data->enemies[j];
			j--;
		}
		data->enemies[j + 1] = temp;
		i++;
	}
}

static void	render_visible_enemies(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->enemy_count)
	{
		if (data->enemies[i].is_active)
		{
			if (fabs(data->enemies[i].angle) < M_PI / 3)
				draw_sprite(data, &data->enemies[i]);
		}
		i++;
	}
}

void	draw_enemies(t_data *data)
{
	// Update AI/pathfinding once per frame
	enemy_ai_update_all(data);
	calculate_enemy_positions(data);
	sort_enemies_by_distance(data);
	render_visible_enemies(data);
}
