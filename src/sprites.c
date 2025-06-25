/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:37:03 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:37:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_sprite_texture_id(t_data *data, int sprite_id)
{
	int	i;

	for (i = 0; i < data->sprite_config_count; i++)
	{
		if (data->sprite_configs[i].id == sprite_id)
			return (i);
	}
	return (-1);
}

void	sort_sprites_by_distance(t_data *data)
{
	int		i;
	int		j;
	t_sprite	temp;

	for (i = 0; i < data->sprite_count; i++)
	{
		double dx = data->sprites[i].x - data->player.pos_x;
		double dy = data->sprites[i].y - data->player.pos_y;
		data->sprites[i].distance = dx * dx + dy * dy;
	}

	for (i = 0; i < data->sprite_count - 1; i++)
	{
		for (j = 0; j < data->sprite_count - i - 1; j++)
		{
			if (data->sprites[j].distance < data->sprites[j + 1].distance)
			{
				temp = data->sprites[j];
				data->sprites[j] = data->sprites[j + 1];
				data->sprites[j + 1] = temp;
			}
		}
	}
}

int	process_map_for_sprites(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->map.grid)
		return (1);
	
	if (!data->sprites)
	{
		data->max_sprites = 100;
		data->sprites = (t_sprite *)safe_malloc_array(data->max_sprites, sizeof(t_sprite), data);
		if (!data->sprites)
			return (1);
		data->sprite_count = 0;
	}
	y = 0;
	while (y < data->map.height && data->sprite_count < data->max_sprites)
	{
		x = 0;
		while (x < data->map.width && data->sprite_count < data->max_sprites)
		{
			if (data->map.grid[y] && x < (int)ft_strlen(data->map.grid[y]))
			{
				if (data->map.grid[y][x] == 'A')
				{
					data->sprites[data->sprite_count].x = x + 0.5;
					data->sprites[data->sprite_count].y = y + 0.5;
					data->sprites[data->sprite_count].texture_id = 0;
					data->sprites[data->sprite_count].distance = 0.0;
					data->sprite_count++;
				}
			}
			x++;
		}
		y++;
	}
	if (data->debug_mode)
		printf_debug("Processed %d sprites\n", data->sprite_count);
	
	return (0);
}
