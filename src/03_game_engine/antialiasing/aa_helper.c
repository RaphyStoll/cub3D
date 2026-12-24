/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aa_helper.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 02:18:51 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 02:21:23 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_pixel_color(t_data *data, int x, int y)
{
	char	*pixel_addr;
	int		pix_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return (0x000000);
	pix_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pix_index;
	return (*(int *)pixel_addr);
}

void	set_pixel_color(t_data *data, int x, int y, int color)
{
	char	*pixel_addr;
	int		pix_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return ;
	pix_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pix_index;
	*(int *)pixel_addr = color;
	(void)color;
}

int	get_img_color(const t_img *img, int x, int y)
{
	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return (0x000000);
	return (*(int *)(img->addr + y * img->line_length
		+ x * (img->bits_per_pixel / 8)));
}

int	get_luminance(int color)
{
	return ((54 * (color >> 16 & 0xFF) + 183 * (color >> 8 & 0xFF)
			+ 19 * (color & 0xFF)) >> 8);
}

// part de b, de 0 a 256
int	mix_colors(int a, int b, int part)
{
	const unsigned int	red_blue = ((a & 0xFF00FFu) * (256 - part)
			+ (b & 0xFF00FFu) * part + 0x800080u) >> 8;
	const unsigned int	green = ((a & 0x00FF00u) * (256 - part)
			+ (b & 0x00FF00u) * part + 0x008000u) >> 8;

	return ((red_blue & 0xFF00FF) | (green & 0x00FF00));
}

// plus petite et plus grande valeur d'une couleur parmi 5 pixels
void	color_range(const int *pixels, int shift, int *range)
{
	int	value;
	int	i;

	range[0] = 255;
	range[1] = 0;
	i = -1;
	while (++i < 5)
	{
		value = pixels[i] >> shift & 0xFF;
		if (value < range[0])
			range[0] = value;
		if (value > range[1])
			range[1] = value;
	}
}

// les filtres lisent cette copie, pour ne pas relire ce qu'ils ecrivent
void	copy_to_tmp(t_data *data)
{
	ft_memcpy(data->aa.tmp_buf.addr, data->img.addr,
		(size_t)data->img.height * data->img.line_length);
}
