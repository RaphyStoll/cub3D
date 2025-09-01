/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_filter_pixel.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:13:25 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 18:13:28 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	calculate_vignette_factor(double dx, double dy, double max_dist,
					t_blur_lookup *lookup);
static double	calculate_alpha(double vignette_factor, double radius,
					double inv_gradient);		
static int		alpha_to_color(double alpha);

void	fill_filter_pixel(t_img *filter, t_pixel_blur p,
			t_blur_calc *calc, t_blur_lookup *lookup)
{
	double	dx;
	double	dy;
	double	vignette_factor;
	double	alpha;
	int		dark_color;

	dx = p.x - calc->center_x;
	dy = p.y - calc->center_y;
	vignette_factor = calculate_vignette_factor(dx, dy, calc->max_distance,
			lookup);
	alpha = calculate_alpha(vignette_factor, p.radius, calc->inv_gradient);
	dark_color = alpha_to_color(alpha);
	((int *)filter->addr)[p.y * filter->width + p.x] = dark_color;
}

static double	calculate_vignette_factor(double dx, double dy, double max_dist,
					t_blur_lookup *lookup)
{
	double	distance_to_be_squared;
	double	distance;
	double	vignette_factor;

	distance_to_be_squared = dx * dx + dy * dy;
	distance = fast_sqrt(lookup, distance_to_be_squared);
	vignette_factor = distance / max_dist;
	if (vignette_factor > 1.0)
		vignette_factor = 1.0;
	return (vignette_factor);
}

static double	calculate_alpha(double vignette_factor, double radius,
					double inv_gradient)
{
	double	alpha;

	if (vignette_factor <= radius)
		alpha = 0.0;
	else
		alpha = (vignette_factor - radius) * inv_gradient;
	if (alpha > 1.0)
		alpha = 1.0;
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
