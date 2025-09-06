/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_img.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+      */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 16:12:00 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 16:12:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	load_image(t_img *img, const char *path, t_data *data)
{
	if (!img || !path || !data)
		return (false);
	img->img = mlx_xpm_file_to_image(data->mlx, (char *)path,
		&img->width, &img->height);
	if (!img->img)
		return (false);
	img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel,
		&img->line_length, &img->endian);
	if (!img->addr)
	{
		mlx_destroy_image(data->mlx, img->img);
		img->img = NULL;
		img->width = 0;
		img->height = 0;
		img->bits_per_pixel = 0;
		img->line_length = 0;
		img->endian = 0;
		return (false);
	}
	return (true);
}