
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:07:31 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 14:07:31 by blucken          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	get_minimap_dist(int i, int j, int center_x, int center_y)
{
	return (sqrt(pow(i - center_x, 2) + pow(j - center_y, 2)));
}

static int	get_pixel_color(t_img *img, int i, int j)
{
	int	index;

	index = j * img->line_length + i * (img->bits_per_pixel / 8);
	return (*(unsigned int *)(img->addr + index));
}

static void	set_pixel_fade(t_img *img, int i, int j, int color, double alpha)
{
	color = (color & 0x00FFFFFF) | ((int)(alpha * 255) << 24);
	my_mlx_pixel_put(img, i, j, color);
}

static void	apply_fade_pixel(t_data *data, int i, int j, t_fade *f)
{
	double	dist;
	int		color;
	double	alpha;

	dist = get_minimap_dist(i, j, f->center_x, f->center_y);
	if (dist > f->max_dist)
	{
		my_mlx_pixel_put(&data->minimap_img, i, j, 0x00000000);
		return ;
	}
	color = get_pixel_color(&data->minimap_img, i, j);
	if (color == 0x00000000)
		return ;
	if (dist > f->fade_start)
	{
		alpha = 1.0 - ((dist - f->fade_start) / (f->max_dist - f->fade_start));
		alpha *= MINIMAP_BASE_OPACITY;
		set_pixel_fade(&data->minimap_img, i, j, color, alpha);
	}
	else
	{
		color = (color & 0x00FFFFFF) | (MINIMAP_INNER_OPACITY << 24);
		my_mlx_pixel_put(&data->minimap_img, i, j, color);
	}
}

void	apply_minimap_fade(t_data *data)
{
	int		i;
	int		j;
	t_fade	f;

	f.center_x = MINIMAP_SIZE / 2;
	f.center_y = MINIMAP_SIZE / 2;
	f.max_dist = MINIMAP_SIZE / 2.0;
	f.fade_ratio = MINIMAP_FADE_RATIO;
	f.fade_start = f.max_dist * f.fade_ratio;
	i = -1;
	while (++i < MINIMAP_SIZE)
	{
		j = -1;
		while (++j < MINIMAP_SIZE)
			apply_fade_pixel(data, i, j, &f);
	}
}
