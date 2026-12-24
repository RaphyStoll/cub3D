/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scale_image.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	average_box(const t_img *src, const t_box *box);
static void	resample(const t_img *src, t_img *dst);
static int	box_end(int index, int src_len, int dst_len);

/* Largest ratio at which a width x height drawing fits in the window. */
double	fit_ratio(int width, int height)
{
	return (fmin((double)WIN_WIDTH / width, (double)WIN_HEIGHT / height));
}

bool	scale_image(t_data *data, t_img *img, double ratio)
{
	t_img	dst;

	if (!img->img || !img->addr)
		return (false);
	dst.width = fmax(1, round(img->width * ratio));
	dst.height = fmax(1, round(img->height * ratio));
	if (dst.width == img->width && dst.height == img->height)
		return (true);
	dst.img = mlx_new_image(data->mlx, dst.width, dst.height);
	if (!dst.img)
		return (false);
	dst.addr = mlx_get_data_addr(dst.img, &dst.bits_per_pixel,
			&dst.line_length, &dst.endian);
	resample(img, &dst);
	mlx_destroy_image(data->mlx, img->img);
	*img = dst;
	return (true);
}

/* Averages every source pixel under each target pixel: thin text survives. */
static void	resample(const t_img *src, t_img *dst)
{
	t_box	box;
	int		x;
	int		y;

	y = -1;
	while (++y < dst->height)
	{
		box.y0 = (long)y * src->height / dst->height;
		box.y1 = box_end(y, src->height, dst->height);
		x = -1;
		while (++x < dst->width)
		{
			box.x0 = (long)x * src->width / dst->width;
			box.x1 = box_end(x, src->width, dst->width);
			put_pixel(dst, x, y, average_box(src, &box));
		}
	}
}

static int	box_end(int index, int src_len, int dst_len)
{
	int	start;
	int	end;

	start = (long)index * src_len / dst_len;
	end = (long)(index + 1) * src_len / dst_len;
	if (end > start)
		return (end);
	return (start + 1);
}

static int	average_box(const t_img *src, const t_box *box)
{
	unsigned int	sum[3];
	unsigned int	color;
	unsigned int	count;
	int				x;
	int				y;

	ft_memset(sum, 0, sizeof(sum));
	y = box->y0 - 1;
	while (++y < box->y1)
	{
		x = box->x0 - 1;
		while (++x < box->x1)
		{
			color = *(unsigned int *)(src->addr + y * src->line_length
					+ x * (src->bits_per_pixel / 8));
			sum[0] += color >> 16 & 0xFF;
			sum[1] += color >> 8 & 0xFF;
			sum[2] += color & 0xFF;
		}
	}
	count = (box->x1 - box->x0) * (box->y1 - box->y0);
	return (sum[0] / count << 16 | sum[1] / count << 8 | sum[2] / count);
}
