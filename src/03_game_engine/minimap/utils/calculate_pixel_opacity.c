/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_pixel_opacity.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 23:17:23 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 23:17:25 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	calculate_pixel_opacity(double dist_center, double radius,
		double cell_dist, int view_radius)
{
	double	edge_fade;
	double	cell_fade;
	double	fade_start;
	double	base_opacity;

	base_opacity = 0.9;
	fade_start = radius * 0.7;
	if (dist_center <= fade_start)
		edge_fade = base_opacity;
	else
		edge_fade = base_opacity * (1.0 - ((dist_center - fade_start)
					/ (radius - fade_start)));
	cell_fade = 1.0 - (cell_dist / (view_radius * 1.0));
	if (cell_fade < 0.4)
		cell_fade = 0.4;
	return (edge_fade * cell_fade);
}
