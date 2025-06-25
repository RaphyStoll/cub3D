/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 19:04:53 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 19:04:53 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	load_texture(t_data *data, t_img *img, char *path)
{
	if (!path)
	{
		ft_dprintf(STDERR_FILENO, ERROR_PATH_EMPTY);
		return (-1);
	}
	printf_debug("Loading texture: %s\n", path);
	img->img = mlx_xpm_file_to_image(data->mlx, path, &img->width, \
		&img->height);
	if (!img->img)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to load texture '%s'\n", path);
		return (-1);
	}
	img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel, \
		&img->line_length, &img->endian);
	if (!img->addr)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to get data address for texture '%s'\n", path);
		mlx_destroy_image(data->mlx, img->img);
		img->img = NULL;
		return (-1);
	}
	printf_debug("Successfully loaded texture %s (%dx%d)\n", \
		path, img->width, img->height);
	return (0);
}

int	load_textures(t_data *data)
{
	if (load_texture(data, &data->textures.north, data->map.north_texture) != 0)
		return (1);
	if (load_texture(data, &data->textures.south, data->map.south_texture) != 0)
		return (1);
	if (load_texture(data, &data->textures.west, data->map.west_texture) != 0)
		return (1);
	if (load_texture(data, &data->textures.east, data->map.east_texture) != 0)
		return (1);
	if (data->map.has_floor_texture)
	{
		if (load_texture(data, &data->textures.floor, data->map.floor_texture) != 0)
		{
			ft_dprintf(STDERR_FILENO, "Error: Could not load floor texture\n");
			return (1);
		}
	}
	if (data->map.has_ceiling_texture)
	{
		if (load_texture(data, &data->textures.ceiling, data->map.ceiling_texture) != 0)
		{
			ft_dprintf(STDERR_FILENO, "Error: Could not load ceiling texture\n");
			return (1);
		}
	}
	return (0);
}

