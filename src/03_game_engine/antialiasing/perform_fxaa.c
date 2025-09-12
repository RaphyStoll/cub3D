/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_fxaa.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 02:09:27 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 02:23:36 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>
#include <types.h>
#include <stdbool.h>
#include <stdlib.h>

#define PIXEL_DEBUG "Pixel (%d,%d) - Original: 0x%06X, Smoothed: 0x%06X\n"

static bool	is_edge_pixel(t_data *data, int x, int y);
static int	apply_aa_filter(t_data *data, int x, int y);
static int	average_colors(int *colors);

void	perform_fxaa(t_data *data)
{
	int	x;
	int	y;
	int	smoothed_color;
	int	original_color;

	if (!data->aa.config.enabled || data->aa.config.type != FXAA)
		return ;
	y = 0;
	while (y < data->img.height - 2)
	{
		x = 0;
		while (x < data->img.width - 2)
		{
			if (is_edge_pixel(data, x, y))
			{
				original_color = get_pixel_color(data, x, y);
				smoothed_color = apply_aa_filter(data, x, y);
				if (DEBUG_AA)
					printf(PIXEL_DEBUG, x, y, original_color, smoothed_color);
				set_pixel_color(data, x, y, smoothed_color);
			}
			x += data->aa.config.intensity;
		}
		y += data->aa.config.intensity;
	}
}

static int	average_colors(int *colors)
{
	int	total_r;
	int	total_g;
	int	total_b;
	int	i;

	total_r = 0;
	total_g = 0;
	total_b = 0;
	i = 0;
	while (i < 4)
	{
		total_r += (colors[i] >> 16) & 0xFF;
		total_g += (colors[i] >> 8) & 0xFF;
		total_b += colors[i] & 0xFF;
		i++;
	}
	return (create_rgb(total_r >> 2, total_g >> 2, total_b >> 2));
}

static int	apply_aa_filter(t_data *data, int x, int y)
{
	int	neighbor_colors[4];

	neighbor_colors[0] = get_pixel_color(data, x, y);
	neighbor_colors[1] = get_pixel_color(data, x + 1, y);
	neighbor_colors[2] = get_pixel_color(data, x, y + 1);
	neighbor_colors[3] = get_pixel_color(data, x + 1, y + 1);
	return (average_colors(neighbor_colors));
}

static bool	is_edge_pixel(t_data *data, int x, int y)
{
	t_edge_pixel	px;

	px.color_diff_threshold = AA_MERGE_MAX;
	px.center_color = get_pixel_color(data, x, y);
	px.right_color = get_pixel_color(data, x + 1, y);
	px.bottom_color = get_pixel_color(data, x, y + 1);
	px.diff_r = abs(((px.center_color >> 16) & 0xFF)
			- ((px.right_color >> 16) & 0xFF));
	px.diff_g = abs(((px.center_color >> 8) & 0xFF)
			- ((px.right_color >> 8) & 0xFF));
	px.diff_b = abs((px.center_color & 0xFF) - (px.right_color & 0xFF));
	if (px.diff_r > px.color_diff_threshold
		|| px.diff_g > px.color_diff_threshold
		|| px.diff_b > px.color_diff_threshold)
		return (true);
	px.diff_r = abs(((px.center_color >> 16) & 0xFF)
			- ((px.bottom_color >> 16) & 0xFF));
	px.diff_g = abs(((px.center_color >> 8) & 0xFF)
			- ((px.bottom_color >> 8) & 0xFF));
	px.diff_b = abs((px.center_color & 0xFF) - (px.bottom_color & 0xFF));
	if (px.diff_r > px.color_diff_threshold
		|| px.diff_g > px.color_diff_threshold
		|| px.diff_b > px.color_diff_threshold)
		return (true);
	return (false);
}


