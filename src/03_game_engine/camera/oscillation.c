/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   oscillation.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:41:14 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 20:42:18 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static unsigned int	get_rotated_pixel(t_img *img, int xr, int yr);
static void			rotate_pixels(t_img *src, t_img *dst,
						double cos_a, double sin_a);

void	rotate_img(t_data *data, int angle)
{
	t_img	*img;
	t_img	tmp;
	double	rad;
	double	cos_a;
	double	sin_a;

	img = &data->img;
	rad = angle * M_PI / 180.0;
	cos_a = cos(rad);
	sin_a = sin(rad);
	tmp = *img;
	tmp.img = mlx_new_image(data->mlx, img->width, img->height);
	tmp.addr = mlx_get_data_addr(tmp.img, &tmp.bits_per_pixel,
			&tmp.line_length, &tmp.endian);
	rotate_pixels(img, &tmp, cos_a, sin_a);
	mlx_destroy_image(data->mlx, img->img);
	img->img = tmp.img;
	img->addr = tmp.addr;
	img->bits_per_pixel = tmp.bits_per_pixel;
	img->line_length = tmp.line_length;
	img->endian = tmp.endian;
}

static unsigned int	get_rotated_pixel(t_img *img, int xr, int yr)
{
	char	*src;

	if (xr >= 0 && xr < img->width && yr >= 0 && yr < img->height)
	{
		src = img->addr + (yr * img->line_length
				+ xr * (img->bits_per_pixel / 8));
		return (*(unsigned int *)src);
	}
	return (0x00000000);
}

static void	rotate_pixels(t_img *src, t_img *dst,
				double cos_a, double sin_a)
{
	t_rotate	r;

	r.color = src->width / 2;
	r.cy = src->height / 2;
	r.y = 0;
	while (r.y < src->height)
	{
		r.x = 0;
		while (r.x < src->width)
		{
			r.xt = r.x - r.cx;
			r.yt = r.y - r.cy;
			r.xr = (int)(r.xt * cos_a - r.yt * sin_a + r.cx);
			r.yr = (int)(r.xt * sin_a + r.yt * cos_a + r.cy);
			r.color = get_rotated_pixel(src, r.xr, r.yr);
			put_pixel(dst, r.x, r.y, r.color);
			r.x++;
		}
		r.y++;
	}
}
