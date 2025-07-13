/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 20:34:43 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:35:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_sprite_texture_id(t_data *data, int sprite_id)
{
	int	i;

	i = 0;
	while (i < data->sprite_config_count)
	{
		if (data->sprite_configs[i].id == sprite_id)
			return (i);
		i++;
	}
	return (-1);
}

static int	initialize_sprites_array(t_data *data)
{
	if (!data->sprites)
	{
		data->max_sprites = 100;
		data->sprites = (t_sprite *)safe_malloc_array(data->max_sprites,
				sizeof(t_sprite), data);
		if (!data->sprites)
			return (1);
		data->sprite_count = 0;
	}
	return (0);
}

static void	add_sprite_at_position(t_data *data, int x, int y)
{
	data->sprites[data->sprite_count].pos_x = x + 0.5;
	data->sprites[data->sprite_count].pos_y = y + 0.5;
	data->sprites[data->sprite_count].type = 'A';
	data->sprites[data->sprite_count].distance = 0.0;
	data->sprites[data->sprite_count].is_active = 1;
	data->sprite_count++;
}

static void	process_map_row(t_data *data, int y)
{
	int	x;

	x = 0;
	while (x < data->map.width && data->sprite_count < data->max_sprites)
	{
		if (data->map.grid[y] && x < (int)ft_strlen(data->map.grid[y]))
		{
			if (data->map.grid[y][x] == 'A')
				add_sprite_at_position(data, x, y);
		}
		x++;
	}
}

int	process_map_for_sprites_old(t_data *data)
{
	int	y;

	if (!data || !data->map.grid)
		return (1);
	if (initialize_sprites_array(data) != 0)
		return (1);
	y = 0;
	while (y < data->map.height && data->sprite_count < data->max_sprites)
	{
		process_map_row(data, y);
		y++;
	}
	if (data->debug_mode)
		printf_debug("Processed %d sprites\n", data->sprite_count);
	return (0);
}
