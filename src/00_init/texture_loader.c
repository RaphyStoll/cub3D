/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_loader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:41:35 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:44:04 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	load_sprites_textures(t_data *data);

int	load_all_textures(t_data *data)
{
	if (load_texture(data, &data->textures.north, data->map.north_texture))
		return (-1);
	if (load_texture(data, &data->textures.south, data->map.south_texture))
		return (-1);
	if (load_texture(data, &data->textures.west, data->map.west_texture))
		return (-1);
	if (load_texture(data, &data->textures.east, data->map.east_texture))
		return (-1);
	if (data->map.has_floor_texture
		&& load_texture(data, &data->textures.floor, data->map.floor_texture))
		return (-1);
	if (data->map.has_ceiling_texture
		&& load_texture(data, &data->textures.ceiling,
			data->map.ceiling_texture))
		return (-1);
	if (data->map.door_texture
		&& load_texture(data, &data->door_texture, data->map.door_texture))
		return (-1);
	if (data->map.enemy_texture
		&& load_texture(data, &data->textures.enemy, data->map.enemy_texture))
		return (-1);
	if (load_sprites_textures(data))
		return (-1);
	return (0);
}

static int	load_sprites_textures(t_data *data)
{
	int	i;
	int	sprite_index;

	i = 0;
	while (i < data->sprite_config_count)
	{
		sprite_index = data->sprite_configs[i].id - 2;
		if (sprite_index >= 0 && sprite_index < 8)
		{
			if (load_texture(data, &data->textures.sprites[sprite_index],
					data->sprite_configs[i].texture_path))
				return (-1);
		}
		i++;
	}
	return (0);
}
