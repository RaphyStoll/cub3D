/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_rotated_cell.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:24:20 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 20:30:16 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	process_cell_pixel(t_data *data, t_cell_point *cell,
		t_cell_params params)
{
	double	dist_center;
	int		center_x;
	int		center_y;

	center_x = MINIMAP_SIZE / 2;
	center_y = MINIMAP_SIZE / 2;
	dist_center = sqrt(pow(cell->px - center_x, 2)
			+ pow(cell->py - center_y, 2));
	if (dist_center > params.radius)
		return ;
	if (is_point_inside_rect(cell->corners, cell->px, cell->py)
		&& (params.color & 0xFF000000))
		my_mlx_pixel_put(&data->minimap_img, cell->px, cell->py, params.color);
}

static void	fill_rotated_cell_loop(t_data *data, t_rect bbox,
			t_cell_point *cell, t_cell_params params)
{
	int	px;
	int	py;

	px = (int)bbox.min_x - 1;
	while (++px <= (int)bbox.max_x)
	{
		py = (int)bbox.min_y - 1;
		while (++py <= (int)bbox.max_y)
		{
			cell->px = px;
			cell->py = py;
			process_cell_pixel(data, cell, params);
		}
	}
}

void	fill_rotated_cell(t_data *data, t_rect bbox, double corners[4][2],
			t_cell_params params)
{
	int				i;
	int				minimap_size;
	t_cell_point	cell;

	minimap_size = MINIMAP_SIZE;
	if (bbox.min_x < 0)
		bbox.min_x = 0;
	if (bbox.min_y < 0)
		bbox.min_y = 0;
	if (bbox.max_x >= minimap_size)
		bbox.max_x = minimap_size - 1;
	if (bbox.max_y >= minimap_size)
		bbox.max_y = minimap_size - 1;
	i = 0;
	while (i < 4)
	{
		cell.corners[i][0] = corners[i][0];
		cell.corners[i][1] = corners[i][1];
		i++;
	}
	fill_rotated_cell_loop(data, bbox, &cell, params);
}
