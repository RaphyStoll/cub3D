/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_duplicate_checker.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:22:16 by blucken           #+#    #+#             */
/*   Updated: 2025/07/01 11:22:19 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_duplicate_textures(t_data *data)
{
	if ((data->map.north_texture && data->map.south_texture && \
		ft_strcmp(data->map.north_texture, data->map.south_texture) == 0) || \
		(data->map.north_texture && data->map.west_texture && \
		ft_strcmp(data->map.north_texture, data->map.west_texture) == 0) || \
		(data->map.north_texture && data->map.east_texture && \
		ft_strcmp(data->map.north_texture, data->map.east_texture) == 0) || \
		(data->map.south_texture && data->map.west_texture && \
		ft_strcmp(data->map.south_texture, data->map.west_texture) == 0) || \
		(data->map.south_texture && data->map.east_texture && \
		ft_strcmp(data->map.south_texture, data->map.east_texture) == 0) || \
		(data->map.west_texture && data->map.east_texture && \
		ft_strcmp(data->map.west_texture, data->map.east_texture) == 0))
		return (1);
	return (0);
}
