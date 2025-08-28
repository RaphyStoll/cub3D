
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_point_inside_rect.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:06:36 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 14:06:36 by blucken          ###   ########.ch       */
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

