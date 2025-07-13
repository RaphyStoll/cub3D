/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_filter_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 12:43:58 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 12:44:08 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	calculate_vignette_factor(double dx, double dy, double max_dist)
{
	double	distance;
	double	vignette_factor;

	distance = sqrt(dx * dx + dy * dy);
	vignette_factor = distance / max_dist;
	if (vignette_factor > 1.0)
		vignette_factor = 1.0;
	return (vignette_factor);
}

static double	calculate_alpha(double vignette_factor, double radius,
					double inv_gradient)
{
	double	alpha;

	if (vignette_factor > radius)
	{
		alpha = (vignette_factor - radius) * inv_gradient;
	}
	else
	{
		if (radius < 0.1)
			alpha = (0.1 - radius + vignette_factor) * inv_gradient;
		else
			alpha = 0.0;
	}
	if (alpha > 2.0)
		alpha = 2.0;
	else if (alpha < 0.0)
		alpha = 0.0;
	return (alpha);
}

static int	alpha_to_color(double alpha)
{
	int	dark_color;

	dark_color = (int)(alpha * 255);
	if (dark_color > 255)
		dark_color = 255;
	return (dark_color << 24);
}

t_img	*allocate_filter_image(t_data *data)
{
	t_img	*filter;

	filter = malloc(sizeof(t_img));
	if (!filter)
		return (NULL);
	filter->img = mlx_new_image(data->mlx, data->img.width, data->img.height);
	if (!filter->img)
		return (safe_free((void **)&filter), NULL);
	filter->addr = mlx_get_data_addr(filter->img, &filter->bits_per_pixel,
			&filter->line_length, &filter->endian);
	filter->width = data->img.width;
	filter->height = data->img.height;
	return (filter);
}

void	fill_filter_pixel(t_img *filter, int x, int y, double radius,
			t_blur_calc *calc)
{
	double	dx;
	double	dy;
	double	vignette_factor;
	double	alpha;
	int		dark_color;

	dx = x - calc->center_x;
	dy = y - calc->center_y;
	vignette_factor = calculate_vignette_factor(dx, dy, calc->max_distance);
	alpha = calculate_alpha(vignette_factor, radius, calc->inv_gradient);
	dark_color = alpha_to_color(alpha);
	((int *)filter->addr)[y * filter->width + x] = dark_color;
}
