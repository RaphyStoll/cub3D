/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_rotated_corners.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:12:17 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 14:12:18 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_corners(double corner_pos[4][2], double half_size);
static void	update_bbox(t_rect *bbox, double x, double y);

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
		rotate_point(corner_pos[i][0], corner_pos[i][1],
			angle, &corners[i][0], &corners[i][1]);
		corners[i][0] += center_x;
		corners[i][1] += center_y;
		update_bbox(&bbox, corners[i][0], corners[i][1]);
	}
	return (bbox);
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
