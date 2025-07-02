/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_config_validation.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 13:20:37 by blucken           #+#    #+#             */
/*   Updated: 2025/07/02 13:20:39 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_floor_definition(t_data *data);
static int	validate_ceiling_definition(t_data *data);
static int	check_required_textures(t_data *data);

int	validate_required_config(t_data *data)
{
	if (check_required_textures(data) == 1)
		return (1);
	if (validate_floor_definition(data) == 1)
		return (1);
	if (validate_ceiling_definition(data) == 1)
		return (1);
	return (0);
}

static int	validate_floor_definition(t_data *data)
{
	int	has_floor_definition;

	has_floor_definition = (data->map.floor_color != -1
			|| data->map.has_floor_texture);
	if (!has_floor_definition)
	{
		ft_dprintf(STDERR_FILENO, "Error: Floor color or texture definition missing\n");
		return (1);
	}
	return (0);
}

static int	validate_ceiling_definition(t_data *data)
{
	int	has_ceiling_definition;

	has_ceiling_definition = (data->map.ceiling_color != -1
			|| data->map.has_ceiling_texture);
	if (!has_ceiling_definition)
	{
		ft_dprintf(STDERR_FILENO, "Error: Ceiling color or texture definition missing\n");
		return (1);
	}
	return (0);
}

static int	check_required_textures(t_data *data)
{
	if (!data->map.north_texture || !data->map.south_texture
		|| !data->map.west_texture || !data->map.east_texture)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MISSING_CONFIG);
		return (1);
	}
	return (0);
}
