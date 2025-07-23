/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_bilinear_optimized.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 18:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/07/22 18:00:00 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>
#include <types.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

// Paramètres optimisés pour la détection d'arêtes
#define EDGE_THRESHOLD_LOW 20
#define EDGE_THRESHOLD_HIGH 50
#define SOBEL_THRESHOLD 100

static int	get_pixel_safe(t_data *data, int x, int y)
{
	char	*pixel_addr;
	int		pixel_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return (0x000000);
	pixel_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pixel_index;
	return (*(int *)pixel_addr);
}

static void	set_pixel_safe(t_data *data, int x, int y, int color)
{
	char	*pixel_addr;
	int		pixel_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return ;
	pixel_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pixel_index;
	*(int *)pixel_addr = color;
}

// Conversion RGB vers luminance pour détection d'arêtes plus précise
static int	get_luminance(int color)
{
	int r = (color >> 16) & 0xFF;
	int g = (color >> 8) & 0xFF;
	int b = color & 0xFF;
	
	return (int)(0.2126 * r + 0.7152 * g + 0.0722 * b);
}

// Détection d'arêtes par gradient Sobel (plus précis que simple différence)
static int	sobel_edge_detection(t_data *data, int x, int y)
{
	int gx, gy;
	int p[9];

	p[0] = get_luminance(get_pixel_safe(data, x - 1, y - 1));
	p[1] = get_luminance(get_pixel_safe(data, x, y - 1));
	p[2] = get_luminance(get_pixel_safe(data, x + 1, y - 1));
	p[3] = get_luminance(get_pixel_safe(data, x - 1, y));
	p[4] = get_luminance(get_pixel_safe(data, x, y));
	p[5] = get_luminance(get_pixel_safe(data, x + 1, y));
	p[6] = get_luminance(get_pixel_safe(data, x - 1, y + 1));
	p[7] = get_luminance(get_pixel_safe(data, x, y + 1));
	p[8] = get_luminance(get_pixel_safe(data, x + 1, y + 1));
	gx = -p[0] + p[2] - 2*p[3] + 2*p[5] - p[6] + p[8];
	gy = -p[0] - 2*p[1] - p[2] + p[6] + 2*p[7] + p[8];
	return (int)sqrt(gx * gx + gy * gy);
}

// Filtre gaussien 3x3 avec poids adaptatifs selon l'intensité de l'arête
static int	gaussian_filter_adaptive(t_data *data, int x, int y, int edge_strength)
{
	int colors[9];
	double weights[9];
	double total_weight = 0.0;
	double r = 0.0, g = 0.0, b = 0.0;
	int i;

	colors[0] = get_pixel_safe(data, x - 1, y - 1);
	colors[1] = get_pixel_safe(data, x, y - 1);
	colors[2] = get_pixel_safe(data, x + 1, y - 1);
	colors[3] = get_pixel_safe(data, x - 1, y);
	colors[4] = get_pixel_safe(data, x, y);
	colors[5] = get_pixel_safe(data, x + 1, y);
	colors[6] = get_pixel_safe(data, x - 1, y + 1);
	colors[7] = get_pixel_safe(data, x, y + 1);
	colors[8] = get_pixel_safe(data, x + 1, y + 1);
	double base_weights[9] = {0.077, 0.123, 0.077, 0.123, 0.200, 0.123, 0.077, 0.123, 0.077};
	double intensity_factor = (edge_strength > EDGE_THRESHOLD_HIGH) ? 0.8 : 1.2;
	for (i = 0; i < 9; i++)
	{
		weights[i] = (i == 4) ? base_weights[i] / intensity_factor : base_weights[i] * intensity_factor;
		total_weight += weights[i];
	}
	for (i = 0; i < 9; i++)
	{
		weights[i] /= total_weight;
		r += ((colors[i] >> 16) & 0xFF) * weights[i];
		g += ((colors[i] >> 8) & 0xFF) * weights[i];
		b += (colors[i] & 0xFF) * weights[i];
	}
	
	return (create_rgb((int)r, (int)g, (int)b));
}

// Version optimisée avec détection Sobel et filtrage adaptatif
void perform_bilinear_optimized(t_data *data)
{
	int	x, y;
	int	edge_strength;
	int	smoothed_color;
	int	original_color;

	if (!data->aa.config.enabled)
		return ;
	y = 1;
	while (y < data->img.height - 1)
	{
		x = 1;
		while (x < data->img.width - 1)
		{
			edge_strength = sobel_edge_detection(data, x, y);
			if (edge_strength > EDGE_THRESHOLD_LOW)
			{
				original_color = get_pixel_safe(data, x, y);
				smoothed_color = gaussian_filter_adaptive(data, x, y, edge_strength);
				if (DEBUG_AA)
					printf("Optimized AA - Pixel (%d,%d) Edge: %d, Original: 0x%06X, Smoothed: 0x%06X\n", 
						x, y, edge_strength, original_color, smoothed_color);
				
				set_pixel_safe(data, x, y, smoothed_color);
			}
			
			x += data->aa.config.intensity;
		}
		y += data->aa.config.intensity;
	}
}
