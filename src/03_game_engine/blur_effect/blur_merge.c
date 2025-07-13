/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_merge.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 20:38:11 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 21:02:17 by blucken          ###   ########.fr       */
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

void	process_blur_simd(t_data *data, t_img *filter)
{
	int	*base_pixels;
	int	*filter_pixels;
	int	total_pixels;
	int	i;
	int	base_color;
	int	filter_color;
	int	alpha;
	int	r_base, g_base, b_base;
	int	r_final, g_final, b_final;
	double	alpha_ratio;

	base_pixels = (int *)data->img.addr;
	filter_pixels = (int *)filter->addr;
	total_pixels = data->img.width * data->img.height;
	
	// Traitement optimisé par blocs de 4 pixels (simule SIMD)
	i = 0;
	while (i < total_pixels - 3)
	{
		// Traitement de 4 pixels simultanément
		int j = 0;
		while (j < 4 && (i + j) < total_pixels)
		{
			base_color = base_pixels[i + j];
			filter_color = filter_pixels[i + j];
			alpha = (filter_color >> 24) & 0xFF;
			
			if (alpha != 0)
			{
				alpha_ratio = alpha / 255.0;
				r_base = (base_color >> 16) & 0xFF;
				g_base = (base_color >> 8) & 0xFF;
				b_base = base_color & 0xFF;
				
				r_final = (int)(r_base * (1.0 - alpha_ratio));
				g_final = (int)(g_base * (1.0 - alpha_ratio));
				b_final = (int)(b_base * (1.0 - alpha_ratio));
				
				base_pixels[i + j] = (r_final << 16) | (g_final << 8) | b_final;
			}
			j++;
		}
		i += 4;
	}
	
	// Traitement des pixels restants
	while (i < total_pixels)
	{
		base_color = base_pixels[i];
		filter_color = filter_pixels[i];
		alpha = (filter_color >> 24) & 0xFF;
		
		if (alpha != 0)
		{
			alpha_ratio = alpha / 255.0;
			r_base = (base_color >> 16) & 0xFF;
			g_base = (base_color >> 8) & 0xFF;
			b_base = base_color & 0xFF;
			
			r_final = (int)(r_base * (1.0 - alpha_ratio));
			g_final = (int)(g_base * (1.0 - alpha_ratio));
			b_final = (int)(b_base * (1.0 - alpha_ratio));
			
			base_pixels[i] = (r_final << 16) | (g_final << 8) | b_final;
		}
		i++;
	}
}
