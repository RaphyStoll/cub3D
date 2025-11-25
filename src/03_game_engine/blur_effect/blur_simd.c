/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_simd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:30:24 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 14:55:36 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	apply_blur_pixel(int *base_pixels, int *filter_pixels, int idx);
static void	apply_blur_batch(int *base_pixels, int *filter_pixels,
				int start, int total_pixels);

/**
 * @brief lol this is not SIMD, at least i try xD
 * 
 * @param data 
 * @param filter 
 */
void	process_blur_simd(t_data *data, t_img *filter)
{
	int	*base_pixels;
	int	*filter_pixels;
	int	total_pixels;
	int	i;

	base_pixels = (int *)data->img.addr;
	filter_pixels = (int *)filter->addr;
	total_pixels = data->img.width * data->img.height;
	i = 0;
	while (i < total_pixels - 3)
	{
		apply_blur_batch(base_pixels, filter_pixels, i, total_pixels);
		i += 4;
	}
	while (i < total_pixels)
	{
		apply_blur_pixel(base_pixels, filter_pixels, i);
		i++;
	}
}

static void	apply_blur_pixel(int *base_pixels, int *filter_pixels, int idx)
{
	t_blur_simd	bs;

	bs.base_color = base_pixels[idx];
	bs.filter_color = filter_pixels[idx];
	bs.alpha = (bs.filter_color >> 24) & 0xFF;
	if (bs.alpha != 0)
	{
		bs.alpha_ratio = bs.alpha / 255.0;
		bs.r_base = (bs.base_color >> 16) & 0xFF;
		bs.g_base = (bs.base_color >> 8) & 0xFF;
		bs.b_base = bs.base_color & 0xFF;
		bs.r_final = (int)(bs.r_base * (1.0 - bs.alpha_ratio));
		bs.g_final = (int)(bs.g_base * (1.0 - bs.alpha_ratio));
		bs.b_final = (int)(bs.b_base * (1.0 - bs.alpha_ratio));
		base_pixels[idx] = (bs.r_final << 16) | (bs.g_final << 8) | bs.b_final;
	}
}

/**
 * @brief 
 * 
 * @attention WTF????
 * 
 * @param base_pixels 
 * @param filter_pixels 
 * @param start 
 * @param total_pixels 
 */
static void	apply_blur_batch(int *base_pixels, int *filter_pixels,
								int start, int total_pixels)
{
	int	j;

	j = 0;
	while (j < 4 && (start + j) < total_pixels)
	{
		apply_blur_pixel(base_pixels, filter_pixels, start + j);
		j++;
	}
}
