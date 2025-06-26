/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_duplicate_checker.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:24:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_north_south_duplication(t_data *data);
static int	check_west_east_duplication(t_data *data);

int	check_duplicate_textures(t_data *data)
{
	if (check_north_south_duplication(data))
		return (1);
	if (check_west_east_duplication(data))
		return (1);
	return (0);
}

static int	check_north_south_duplication(t_data *data)
{
	if ((data->map.north_texture && data->map.south_texture && 
		 ft_strcmp(data->map.north_texture, data->map.south_texture) == 0) ||
		(data->map.north_texture && data->map.west_texture && 
		 ft_strcmp(data->map.north_texture, data->map.west_texture) == 0) ||
		(data->map.north_texture && data->map.east_texture && 
		 ft_strcmp(data->map.north_texture, data->map.east_texture) == 0))
		return (1);
	return (0);
}

static int	check_west_east_duplication(t_data *data)
{
	if ((data->map.south_texture && data->map.west_texture && 
		 ft_strcmp(data->map.south_texture, data->map.west_texture) == 0) ||
		(data->map.south_texture && data->map.east_texture && 
		 ft_strcmp(data->map.south_texture, data->map.east_texture) == 0) ||
		(data->map.west_texture && data->map.east_texture && 
		 ft_strcmp(data->map.west_texture, data->map.east_texture) == 0))
		return (1);
	return (0);
}
