/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:14:35 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:14:50 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	init_sprites_array_if_needed(t_data *data)
{
	if (!data->sprites)
	{
		printf_debug("Initializing sprites array in add_sprite\n");
		data->sprites = (t_sprite *)safe_malloc(sizeof(t_sprite)
				* data->max_sprites, data);
		if (!data->sprites)
		{
			printf_debug("Error: Failed to allocate sprites array\n");
			return (1);
		}
		ft_memset(data->sprites, 0, sizeof(t_sprite) * data->max_sprites);
	}
	return (0);
}

int	add_sprite(t_data *data, double x, double y, char type)
{
	if (!data)
	{
		printf_debug("Error: data is NULL in add_sprite\n");
		return (1);
	}
	if (init_sprites_array_if_needed(data))
		return (1);
	if (data->sprite_count >= data->max_sprites)
	{
		printf_debug("Warning: Maximum number of sprites reached (%d)\n",
			data->max_sprites);
		return (1);
	}
	x += DELTA_X;
	y += DELTA_Y;
	data->sprites[data->sprite_count].pos_x = x;
	data->sprites[data->sprite_count].pos_y = y;
	data->sprites[data->sprite_count].type = type;
	data->sprites[data->sprite_count].is_active = 1;
	data->sprites[data->sprite_count].scale = 1.0;
	data->sprites[data->sprite_count].z_offset = 0;
	if (type == 'I')
		data->sprites[data->sprite_count].z_offset = 10.0;
	data->sprite_count++;
	printf_debug("Added sprite type '%c' at (%.2f, %.2f), total: %d\n",
		type, x, y, data->sprite_count);
	return (0);
}
