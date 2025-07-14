/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 15:59:59 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 16:00:39 by blucken          ###   ########.fr       */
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
	if (x < 0 || y < 0 || x >= WIN_WIDTH || y >= WIN_HEIGHT)
		return ;
	char	*dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	unsigned int old_color = *(unsigned int*)dst;
	int	old_r = (old_color >> 16) & 0xFF;
	int	old_g = (old_color >> 8) & 0xFF;
	int	old_b = old_color & 0xFF;
	int	new_r = (new_color >> 16) & 0xFF;
	int	new_g = (new_color >> 8) & 0xFF;
	int	new_b = new_color & 0xFF;
	int	r = (int)(old_r * (1.0 - alpha) + new_r * alpha);
	int	g = (int)(old_g * (1.0 - alpha) + new_g * alpha);
	int	b = (int)(old_b * (1.0 - alpha) + new_b * alpha);
	r = r > 255 ? 255 : r;
	g = g > 255 ? 255 : g;
	b = b > 255 ? 255 : b;
	int blended_color = (r << 16) | (g << 8) | b;
	*(unsigned int*)dst = blended_color;
}
