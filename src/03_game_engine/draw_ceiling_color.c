/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ceiling_color.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:35:28 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 18:35:50 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void
draw_ceiling_color(t_data *data)
{
	int x;
	int y;
	int end_y;

	end_y = WIN_HEIGHT / 2;
	y = 0;
	while (y < end_y)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			my_mlx_pixel_put(&data->img, x, y, data->map.ceiling_color);
			x++;
		}
		y++;
	}
}
