/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_definition_checker.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:20:26 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_north_south_definitions(t_data *data, char *identifier);
static int	check_west_east_definitions(t_data *data, char *identifier);
static int	is_identifier_already_defined(t_data *data, char *identifier);

int	check_duplicate_texture_definitions(t_data *data, char *identifier)
{
	if (!identifier || !data)
		return (0);
	return (is_identifier_already_defined(data, identifier));
}

static int	check_north_south_definitions(t_data *data, char *identifier)
{
	if (ft_strcmp(identifier, "NO") == 0 && data->map.north_texture)
		return (1);
	if (ft_strcmp(identifier, "SO") == 0 && data->map.south_texture)
		return (1);
	return (0);
}

static int	check_west_east_definitions(t_data *data, char *identifier)
{
	if (ft_strcmp(identifier, "WE") == 0 && data->map.west_texture)
		return (1);
	if (ft_strcmp(identifier, "EA") == 0 && data->map.east_texture)
		return (1);
	return (0);
}

static int	is_identifier_already_defined(t_data *data, char *identifier)
{
	if (check_north_south_definitions(data, identifier))
		return (1);
	if (check_west_east_definitions(data, identifier))
		return (1);
	return (0);
}
