/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:32:35 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 17:00:32 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	validate_map_structure(t_data *data)
{
	if (validate_map_walls(data) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_WALLS), 1);
	if (validate_player_position(data) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_WALLS), 1);
	return (0);
}

int	initialize_game_objects(t_data *data)
{
	init_doors(data);
	detect_doors(data);
	if (!data->sprites)
	{
		if (data->max_sprites > 0)
			data->max_sprites = data->max_sprites;
		else
			data->max_sprites = 100;
		data->sprites = (t_sprite *)safe_malloc_array(data->max_sprites,
				sizeof(t_sprite), data);
		if (!data->sprites)
			return (ft_dprintf(STDERR_FILENO, ERROR_MALLOC), 1);
		ft_memset(data->sprites, 0, sizeof(t_sprite) * data->max_sprites);
		data->sprite_count = 0;
	}
	return (0);
}

int	initialize_sprites(t_data *data)
{
	if (!data->map.grid)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_INIT), 1);
	if (data->debug_mode)
		printf_debug("=== Processing map for sprites ===\n");
	if (process_map_for_sprites(data))
		return (ft_dprintf(STDERR_FILENO, ERROR_SPRITE_PROCESS), 1);
	return (0);
}

int	textures_loader(t_data *data)
{
	if (load_all_textures(data))
		return (ft_dprintf(STDERR_FILENO, ERROR_TEXTURES_LOAD), 1);
	if (data->debug_mode && data->map.grid)
		print_map_debug(data);
	return (0);
}
