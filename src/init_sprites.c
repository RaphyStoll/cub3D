/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_sprites.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:17:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	allocate_sprites_memory(t_data *data);
static void	set_default_sprite_count(t_data *data);
static void	validate_sprites_allocation(t_data *data);

void	init_sprites_array(t_data *data)
{
	set_default_sprite_count(data);
	allocate_sprites_memory(data);
	validate_sprites_allocation(data);
}

static void	set_default_sprite_count(t_data *data)
{
	data->max_sprites = 100;
	data->sprite_count = 0;
	data->sprite_config_count = 0;
}

static void	allocate_sprites_memory(t_data *data)
{
	data->sprites = safe_malloc(sizeof(t_sprite) * data->max_sprites, data);
}

static void	validate_sprites_allocation(t_data *data)
{
	if (!data->sprites)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MALLOC);
		cleanup(data);
		exit(1);
	}
}
