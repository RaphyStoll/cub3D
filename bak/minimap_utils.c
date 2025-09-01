/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:54:28 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 16:54:29 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate_point(double x, double y, double angle, double *rx, double *ry)
{
	*rx = x * cos(angle) - (-y) * sin(angle);
	*ry = x * sin(angle) + (-y) * cos(angle);
	*ry = -*ry;
}

static void	init_corners(double corner_pos[4][2], double half_size)
{
	corner_pos[0][0] = -half_size;
	corner_pos[0][1] = -half_size;
	corner_pos[1][0] = half_size;
	corner_pos[1][1] = -half_size;
	corner_pos[2][0] = half_size;
	corner_pos[2][1] = half_size;
	corner_pos[3][0] = -half_size;
	corner_pos[3][1] = half_size;
}

static void	update_bbox(t_rect *bbox, double x, double y)
{
	if (x < bbox->min_x)
		bbox->min_x = x;
	if (y < bbox->min_y)
		bbox->min_y = y;
	if (x > bbox->max_x)
		bbox->max_x = x;
	if (y > bbox->max_y)
		bbox->max_y = y;
}

t_rect	calculate_rotated_corners(double corners[4][2], int center_x,
		int center_y, double angle, double half_size)
{
	double	corner_pos[4][2];
	t_rect	bbox;
	int		i;

	init_corners(corner_pos, half_size);
	bbox.min_x = MINIMAP_SIZE;
	bbox.min_y = MINIMAP_SIZE;
	bbox.max_x = 0;
	bbox.max_y = 0;
	i = -1;
	while (++i < 4)
	{
		rotate_point((t_rot_pt){corner_pos[i][0], corner_pos[i][1],
			angle, &corners[i][0], &corners[i][1]});
		corners[i][0] += center_x;
		corners[i][1] += center_y;
		update_bbox(&bbox, corners[i][0], corners[i][1]);
	}
	return (bbox);
}

static int	edge_cross_product(double corners[4][2], int i, int px, int py)
{
	int		j;
	double	edge_x;
	double	edge_y;
	double	to_point_x;
	double	to_point_y;
	double	cross_product;

	j = (i + 1) % 4;
	edge_x = corners[j][0] - corners[i][0];
	edge_y = corners[j][1] - corners[i][1];
	to_point_x = px - corners[i][0];
	to_point_y = py - corners[i][1];
	cross_product = edge_x * to_point_y - edge_y * to_point_x;
	return (cross_product < 0);
}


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
