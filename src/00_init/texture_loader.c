/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_loader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 13:53:42 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 13:54:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
	return (0);
}
