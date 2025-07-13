/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_position_calculator.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:15:59 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:16:12 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	process_sprite_movement(t_data *data, t_sprite *sprite)
{
	(void)data;
	(void)sprite;
}

static void	calculate_sprite_distance_and_angle(t_data *data, t_sprite *sprite)
{
	double	dx;
	double	dy;

	dx = sprite->pos_x - data->player.pos_x;
	dy = sprite->pos_y - data->player.pos_y;
	sprite->distance = sqrt(dx * dx + dy * dy);
	sprite->angle = atan2(dy, dx) - atan2(data->player.dir_y,
			data->player.dir_x);
	while (sprite->angle > M_PI)
		sprite->angle -= 2 * M_PI;
	while (sprite->angle < -M_PI)
		sprite->angle += 2 * M_PI;
}

void	calculate_sprite_positions(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->sprite_count)
	{
		if (data->sprites[i].is_active)
		{
			process_sprite_movement(data, &data->sprites[i]);
			calculate_sprite_distance_and_angle(data, &data->sprites[i]);
		}
		i++;
	}
}
