/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_merge.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:35:45 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 20:35:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	blend_pixel_colors(int base_color, int alpha);
static void	process_pixel_merge(int *base_pixels, int *filter_pixels,
				int offset);

void	merge_filter_with_image(t_data *data, t_img *filter)
{
	int	y;
	int	*base_pixels;
	int	*filter_pixels;
	int	x;
	int	offset;

	base_pixels = (int *)data->img.addr;
	filter_pixels = (int *)filter->addr;
	y = 0;
	while (y < data->img.height)
	{
		x = 0;
		while (x < data->img.width)
		{
			offset = y * data->img.width + x;
			process_pixel_merge(base_pixels, filter_pixels, offset);
			x++;
		}
		y++;
	}
}

static int	blend_pixel_colors(int base_color, int alpha)
{
	t_blend_pixel	bp;

	bp.alpha_ratio = alpha / 255.0;
	bp.r_base = (base_color >> 16) & 0xFF;
	bp.g_base = (base_color >> 8) & 0xFF;
	bp.b_base = base_color & 0xFF;
	bp.r_final = (int)(bp.r_base * (1.0 - bp.alpha_ratio));
	bp.g_final = (int)(bp.g_base * (1.0 - bp.alpha_ratio));
	bp.b_final = (int)(bp.b_base * (1.0 - bp.alpha_ratio));
	return ((bp.r_final << 16) | (bp.g_final << 8) | bp.b_final);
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
