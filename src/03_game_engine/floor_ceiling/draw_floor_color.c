/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_color.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:43:04 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:43:07 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void draw_floor_color(t_data *data)
{
	int x;
	int y;
	int start_y;

	start_y = WIN_HEIGHT / 2;
	y = start_y;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			put_pixel(&data->img, x, y, data->map.floor_color);
			x++;
		}
		y++;
	}
}
