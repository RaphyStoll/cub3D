/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 14:34:43 by blucken           #+#    #+#             */
/*   Updated: 2025/08/25 14:36:46 by blucken          ###   ########.fr       */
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
		*(unsigned int*)dst = color;
	}
}

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int*)dst = color;
}

void	my_mlx_pixel_put_blend(t_img *img, int x, int y, int new_color, double alpha)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIN_WIDTH || y >= WIN_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int*)dst = ((((int)((((*(unsigned int*)dst) >> 16) & 0xFF)
	* (1.0 - alpha) + ((new_color >> 16) & 0xFF) * alpha)) &255) << 16)
	| ((((int)((((*(unsigned int*)dst) >> 8) & 0xFF) * (1.0 - alpha)
	+ ((new_color >> 8) & 0xFF) * alpha)) &255) << 8)
	| ((int)(((*(unsigned int*)dst) & 0xFF) * (1.0 - alpha)
	+ (new_color & 0xFF) * alpha) &255);
}
