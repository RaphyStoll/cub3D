/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_config_validation.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:27:07 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 16:27:09 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_floor_definition(t_data *data);
static int	validate_ceiling_definition(t_data *data);
static int	check_required_textures(t_data *data);

int	validate_required_config(t_data *data)
{
	return (check_required_textures(data) || validate_floor_definition(data)
		|| validate_ceiling_definition(data));
}

static int	validate_floor_definition(t_data *data)
{
	int	has_floor_definition;

	has_floor_definition = (data->map.floor_color != -1
			|| data->map.has_floor_texture);
	if (!has_floor_definition)
		return (ft_dprintf(STDERR_FILENO, ERROR_F_COLOR_MISS), 1);
	return (0);
}

static int	validate_ceiling_definition(t_data *data)
{
	int	has_ceiling_definition;

	has_ceiling_definition = (data->map.ceiling_color != -1
			|| data->map.has_ceiling_texture);
	if (!has_ceiling_definition)
		return (ft_dprintf(STDERR_FILENO, ERROR_C_COLOR_MISS), 1);
	return (0);
}

static int	check_required_textures(t_data *data)
{
	if (!data->map.north_texture || !data->map.south_texture
		|| !data->map.west_texture || !data->map.east_texture)
		return (ft_dprintf(STDERR_FILENO, ERROR_MISSING_CONFIG), 1);
	return (0);
}
