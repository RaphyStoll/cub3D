/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_shapes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	fill_rect(t_img *img, t_area r, int color)
{
	int	x;
	int	y;

	y = r.y - 1;
	while (++y < r.y + r.height)
	{
		x = r.x - 1;
		while (++x < r.x + r.width)
			put_pixel(img, x, y, color);
	}
}

/* Black is transparent, as in the sprites; an unlit picture keeps its shape. */
void	draw_scaled(t_img *dst, const t_img *src, t_area r, bool lit)
{
	unsigned int	color;
	int				x;
	int				y;

	y = -1;
	while (++y < r.height)
	{
		x = -1;
		while (++x < r.width)
		{
			color = *(unsigned int *)(src->addr
					+ y * src->height / r.height * src->line_length
					+ x * src->width / r.width * (src->bits_per_pixel / 8));
			if ((color & 0xFFFFFF) == 0)
				continue ;
			if (!lit)
				color = 0x303040;
			put_pixel(dst, r.x + x, r.y + y, color & 0xFFFFFF);
		}
	}
}
