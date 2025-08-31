/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:44:37 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:44:44 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x >= 0 && x < WIN_WIDTH && y >= 0 && y < WIN_HEIGHT)
	{
		dst = img->addr + (y * img->line_length + x
				* (img->bits_per_pixel / 8));
		*(unsigned int *)dst = color;
	}
}

void	pixel_put_blend(t_img *img, t_pixel p)
{
	char	*dst;

	if (p.x < 0 || p.y < 0 || p.x >= WIN_WIDTH || p.y >= WIN_HEIGHT)
		return ;
	dst = img->addr + (p.y * img->line_length + p.x
			* (img->bits_per_pixel / 8));
	*(unsigned int *)dst = ((((int)((((*(unsigned int *)dst) >> 16) & 0xFF)
						* (1.0 - p.alpha) + ((p.new_color >> 16) & 0xFF)
						* p.alpha)) & 255) << 16)
		| ((((int)((((*(unsigned int *)dst) >> 8) & 0xFF) * (1.0 - p.alpha)
						+ ((p.new_color >> 8) & 0xFF) * p.alpha)) & 255) << 8)
		| ((int)(((*(unsigned int *)dst) & 0xFF) * (1.0 - p.alpha)
				+ (p.new_color & 0xFF) * p.alpha) & 255);
}
