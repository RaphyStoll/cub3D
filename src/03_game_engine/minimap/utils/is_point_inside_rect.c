/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_point_inside_rect.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:49:53 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 16:51:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	edge_cross_product(double corners[4][2], int i, int px, int py);

int	is_point_inside_rect(double corners[4][2], int px, int py)
{
	int	i;

	i = -1;
	while (++i < 4)
	{
		if (edge_cross_product(corners, i, px, py))
			return (0);
	}
	return (1);
}

static int	edge_cross_product(double corners[4][2], int i, int px, int py)
{
	t_cross_product	c;

	c.j = (i + 1) % 4;
	c.edge_x = corners[c.j][0] - corners[i][0];
	c.edge_y = corners[c.j][1] - corners[i][1];
	c.to_point_x = px - corners[i][0];
	c.to_point_y = py - corners[i][1];
	c.cross_product = c.edge_x * c.to_point_y - c.edge_y * c.to_point_x;
	return (c.cross_product < 0);
}
