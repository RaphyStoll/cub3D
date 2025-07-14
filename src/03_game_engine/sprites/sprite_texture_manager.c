/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_texture_manager.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 16:38:57 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:11:53 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_img	*get_sprite_texture(t_data *data, char type)
{
	int	index;

	if (type == 'X')
		return (&data->textures.enemy);
	else if (type >= '2' && type <= '9')
	{
		index = type - '2';
		if (index >= 0 && index < 8 && data->textures.sprites[index].img)
			return (&data->textures.sprites[index]);
	}
	printf_debug("Warning: No texture found for sprite type '%c'\n", type);
	return (NULL);
}
