/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_properties.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 16:38:57 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:11:53 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	set_enemy_size(t_data *data, int index, double scale, int z_offset)
{
	if (index < 0 || index >= data->enemy_count)
		return ;
	data->enemies[index].scale = scale;
	data->enemies[index].z_offset = z_offset;
}
