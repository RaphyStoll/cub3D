/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   oscillation.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 19:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/07/14 19:01:25 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	rotate_img(t_data *data, int angle)
{
	t_img *img = &data->img;
	int w = img->width;
	int h = img->height;
	int cx = w / 2;
	int cy = h / 2;
	double rad = angle * M_PI / 180.0;
	double cos_a = cos(rad);
	double sin_a = sin(rad);

	// Créer une image temporaire
	t_img tmp = *img;
	tmp.img = mlx_new_image(data->mlx, w, h);
	tmp.addr = mlx_get_data_addr(tmp.img, &tmp.bits_per_pixel, &tmp.line_length, &tmp.endian);

	for (int y = 0; y < h; y++)
	{
		for (int x = 0; x < w; x++)
		{
			int xt = x - cx;
			int yt = y - cy;
			int xr = (int)(xt * cos_a - yt * sin_a + cx);
			int yr = (int)(xt * sin_a + yt * cos_a + cy);
			if (xr >= 0 && xr < w && yr >= 0 && yr < h)
			{
				char *src = img->addr + (yr * img->line_length + xr * (img->bits_per_pixel / 8));
				unsigned int color = *(unsigned int*)src;
				my_mlx_pixel_put(&tmp, x, y, color);
			}
			else
			{
				my_mlx_pixel_put(&tmp, x, y, 0x00000000);
			}
		}
	}
	// Remplacer l'image d'origine
	mlx_destroy_image(data->mlx, img->img);
	img->img = tmp.img;
	img->addr = tmp.addr;
	img->bits_per_pixel = tmp.bits_per_pixel;
	img->line_length = tmp.line_length;
	img->endian = tmp.endian;
}