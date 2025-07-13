/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_merge.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 23:15:00 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 23:20:42 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	blend_pixel_colors(int base_color, int alpha)
{
	double	alpha_ratio;
	int		r_base;
	int		g_base;
	int		b_base;
	int		r_final;
	int		g_final;
	int		b_final;

	alpha_ratio = alpha / 255.0;
	r_base = (base_color >> 16) & 0xFF;
	g_base = (base_color >> 8) & 0xFF;
	b_base = base_color & 0xFF;
	r_final = (int)(r_base * (1.0 - alpha_ratio));
	g_final = (int)(g_base * (1.0 - alpha_ratio));
	b_final = (int)(b_base * (1.0 - alpha_ratio));
	return ((r_final << 16) | (g_final << 8) | b_final);
}

static void	process_pixel_merge(int *base_pixels, int *filter_pixels,
				int offset)
{
	int	base_color;
	int	filter_color;
	int	alpha;

	base_color = base_pixels[offset];
	filter_color = filter_pixels[offset];
	alpha = (filter_color >> 24) & 0xFF;
	if (alpha != 0)
		base_pixels[offset] = blend_pixel_colors(base_color, alpha);
}

static void	process_image_row(t_data *data, t_img *filter, int y)
{
	int	*base_pixels;
	int	*filter_pixels;
	int	x;
	int	offset;

	base_pixels = (int *)data->img.addr;
	filter_pixels = (int *)filter->addr;
	x = 0;
	while (x < data->img.width)
	{
		offset = y * data->img.width + x;
		process_pixel_merge(base_pixels, filter_pixels, offset);
		x++;
	}
}

void	merge_filter_with_image(t_data *data, t_img *filter)
{
	int	y;

	y = 0;
	while (y < data->img.height)
	{
		process_image_row(data, filter, y);
		y++;
	}
}
