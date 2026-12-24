/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_trilinear.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	edge_strength(t_img *img, int x, int y);
static int	average_square(t_img *img, int x, int y, int size);

// melange deux niveaux de flou (2x2 et 4x4) selon la force du contour
void	perform_trilinear(t_data *data)
{
	t_img	*src;
	int		x;
	int		y;
	int		strength;

	copy_to_tmp(data);
	src = &data->aa.tmp_buf;
	y = 0;
	while (++y < data->img.height - 2)
	{
		x = 0;
		while (++x < data->img.width - 2)
		{
			strength = edge_strength(src, x, y);
			if (strength > AA_MERGE_MAX)
				set_pixel_color(data, x, y, mix_colors(
						average_square(src, x, y, 2),
						average_square(src, x - 1, y - 1, 4), strength / 2));
		}
	}
}

static int	edge_strength(t_img *img, int x, int y)
{
	const int	center = get_luminance(get_img_color(img, x, y));

	return (fmax(abs(center - get_luminance(get_img_color(img, x + 1, y))),
			abs(center - get_luminance(get_img_color(img, x, y + 1)))));
}

static int	average_square(t_img *img, int x, int y, int size)
{
	int	sum[3];
	int	color;
	int	i;

	ft_memset(sum, 0, sizeof(sum));
	i = -1;
	while (++i < size * size)
	{
		color = get_img_color(img, x + i % size, y + i / size);
		sum[0] += color >> 16 & 0xFF;
		sum[1] += color >> 8 & 0xFF;
		sum[2] += color & 0xFF;
	}
	return (create_rgb(sum[0] / i, sum[1] / i, sum[2] / i));
}
