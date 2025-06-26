/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:35:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:49:16 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_texture_loading(t_data *data, t_img *img, char *path);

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
	return (validate_texture_loading(data, img, path));
}

static int	validate_texture_loading(t_data *data, t_img *img, char *path)
{
	img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel,
		&img->line_length, &img->endian);
	if (!img->addr)
	{
		ft_dprintf(STDERR_FILENO, 
			"Error: Failed to get data address for texture '%s'\n", path);
		mlx_destroy_image(data->mlx, img->img);
		img->img = NULL;
		return (-1);
	}
	printf_debug("Successfully loaded texture %s (%dx%d)\n",
		path, img->width, img->height);
	return (0);
}
