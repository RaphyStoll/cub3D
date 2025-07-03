/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_sprites.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 13:54:41 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 13:54:50 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_default_sprite_count(t_data *data);

void	init_sprites_array(t_data *data)
{
	set_default_sprite_count(data);
	if (!set(data->sprites, safe_malloc(sizeof(t_sprite)
				* data->max_sprites, data)))
	{
		ft_dprintf(STDERR_FILENO, ERROR_MALLOC);
		cleanup(data);
		exit(1);
	}
}

static void	set_default_sprite_count(t_data *data)
{
	data->max_sprites = 100;
	data->sprite_count = 0;
	data->sprite_config_count = 0;
}
