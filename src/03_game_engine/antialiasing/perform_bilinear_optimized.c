/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_bilinear_optimized.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define EDGE_THRESHOLD_HIGH 50
#define SOBEL_THRESHOLD 100

static int	sobel_edge_detection(t_img *img, int x, int y);
static int	gaussian_filter_adaptive(t_img *img, int x, int y, int center);

// contours trouves par Sobel, puis flou gaussien 3x3
void	perform_bilinear_optimized(t_data *data)
{
	int	x;
	int	y;
	int	strength;

	copy_to_tmp(data);
	y = 0;
	while (++y < data->img.height - 1)
	{
		x = 0;
		while (++x < data->img.width - 1)
		{
			strength = sobel_edge_detection(&data->aa.tmp_buf, x, y);
			if (strength > SOBEL_THRESHOLD + EDGE_THRESHOLD_HIGH)
				set_pixel_color(data, x, y, gaussian_filter_adaptive(
						&data->aa.tmp_buf, x, y, 4));
			else if (strength > SOBEL_THRESHOLD)
				set_pixel_color(data, x, y, gaussian_filter_adaptive(
						&data->aa.tmp_buf, x, y, 8));
		}
	}
}

static int	sobel_edge_detection(t_img *img, int x, int y)
{
	int	p[8];
	int	gx;
	int	gy;

	p[0] = get_luminance(get_img_color(img, x - 1, y - 1));
	p[1] = get_luminance(get_img_color(img, x, y - 1));
	p[2] = get_luminance(get_img_color(img, x + 1, y - 1));
	p[3] = get_luminance(get_img_color(img, x - 1, y));
	p[4] = get_luminance(get_img_color(img, x + 1, y));
	p[5] = get_luminance(get_img_color(img, x - 1, y + 1));
	p[6] = get_luminance(get_img_color(img, x, y + 1));
	p[7] = get_luminance(get_img_color(img, x + 1, y + 1));
	gx = -p[0] + p[2] - 2 * p[3] + 2 * p[4] - p[5] + p[7];
	gy = -p[0] - 2 * p[1] - p[2] + p[5] + 2 * p[6] + p[7];
	return (abs(gx) + abs(gy));
}

// poids 1 2 1 autour du centre ; plus le centre pese, moins on floute
static int	gaussian_filter_adaptive(t_img *img, int x, int y, int center)
{
	static const int	weights[9] = {1, 2, 1, 2, 0, 2, 1, 2, 1};
	int					sum[3];
	int					color;
	int					weight;
	int					i;

	ft_memset(sum, 0, sizeof(sum));
	i = -1;
	while (++i < 9)
	{
		weight = weights[i];
		if (i == 4)
			weight = center;
		color = get_img_color(img, x + i % 3 - 1, y + i / 3 - 1);
		sum[0] += (color >> 16 & 0xFF) * weight;
		sum[1] += (color >> 8 & 0xFF) * weight;
		sum[2] += (color & 0xFF) * weight;
	}
	return (create_rgb(sum[0] / (12 + center), sum[1] / (12 + center),
			sum[2] / (12 + center)));
}
