/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_definition_checker.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 11:11:21 by blucken           #+#    #+#             */
/*   Updated: 2025/06/27 11:11:25 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_definitions(t_data *data, char *identifier);

int	check_duplicate_texture_definitions(t_data *data, char *identifier)
{
	if (!identifier || !data)
		return (0);
	return (check_definitions(data, identifier));
}

static int	check_definitions(t_data *data, char *identifier)
{
	if (ft_strcmp(identifier, "WE") == 0 && data->map.west_texture)
		return (1);
	if (ft_strcmp(identifier, "EA") == 0 && data->map.east_texture)
		return (1);
	if (ft_strcmp(identifier, "NO") == 0 && data->map.north_texture)
		return (1);
	if (ft_strcmp(identifier, "SO") == 0 && data->map.south_texture)
		return (1);
	return (0);
}
