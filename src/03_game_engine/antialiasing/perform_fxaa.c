/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_fxaa.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	find_edge(t_data *data, t_fxaa_edge *e, int x, int y);
static int	blur_along_edge(t_data *data, t_fxaa_edge *e, int x, int y);
static int	sample_pixel(t_img *img, float x, float y);

// floute dans le sens du contour, sur 8 pixels au plus
void	perform_fxaa(t_data *data)
{
	t_fxaa_edge	edge;
	int			x;
	int			y;

	copy_to_tmp(data);
	y = 0;
	while (++y < data->img.height - 1)
	{
		x = 0;
		while (++x < data->img.width - 1)
		{
			if (find_edge(data, &edge, x, y))
				set_pixel_color(data, x, y, blur_along_edge(data, &edge, x, y));
		}
	}
}

static bool	find_edge(t_data *data, t_fxaa_edge *e, int x, int y)
{
	t_img *const	src = &data->aa.tmp_buf;
	int				luma[5];
	int				i;

	luma[0] = get_luminance(get_img_color(src, x - 1, y - 1));
	luma[1] = get_luminance(get_img_color(src, x + 1, y - 1));
	luma[2] = get_luminance(get_img_color(src, x - 1, y + 1));
	luma[3] = get_luminance(get_img_color(src, x + 1, y + 1));
	luma[4] = get_luminance(get_img_color(src, x, y));
	e->min = luma[4];
	e->max = luma[4];
	i = -1;
	while (++i < 4)
	{
		if (luma[i] < e->min)
			e->min = luma[i];
		if (luma[i] > e->max)
			e->max = luma[i];
	}
	e->dir_x = luma[2] + luma[3] - luma[0] - luma[1];
	e->dir_y = luma[0] + luma[2] - luma[1] - luma[3];
	e->sum = luma[0] + luma[1] + luma[2] + luma[3];
	return (e->max - e->min > data->aa.config.fxaa.threshold * 255);
}

static int	blur_along_edge(t_data *data, t_fxaa_edge *e, int x, int y)
{
	const t_fxaa	*fxaa = &data->aa.config.fxaa;
	t_img *const	src = &data->aa.tmp_buf;
	float			scale;
	int				near;
	int				far;

	scale = 1.0f / (fminf(fabsf(e->dir_x), fabsf(e->dir_y))
			+ fmaxf(e->sum / 4 * fxaa->reduce_multi, fxaa->reduce_min * 255));
	e->dir_x = fmaxf(-fxaa->span_max, fminf(fxaa->span_max, e->dir_x * scale));
	e->dir_y = fmaxf(-fxaa->span_max, fminf(fxaa->span_max, e->dir_y * scale));
	near = mix_colors(sample_pixel(src, x - e->dir_x / 6, y - e->dir_y / 6),
			sample_pixel(src, x + e->dir_x / 6, y + e->dir_y / 6), 128);
	far = mix_colors(sample_pixel(src, x - e->dir_x / 2, y - e->dir_y / 2),
			sample_pixel(src, x + e->dir_x / 2, y + e->dir_y / 2), 128);
	far = mix_colors(near, far, 128);
	if (get_luminance(far) < e->min || get_luminance(far) > e->max)
		return (near);
	return (far);
}

static int	sample_pixel(t_img *img, float x, float y)
{
	const int	x0 = fmaxf(0, fminf(img->width - 2, x));
	const int	y0 = fmaxf(0, fminf(img->height - 2, y));
	const int	part_x = fmaxf(0, fminf(1, x - x0)) * 256;
	const int	part_y = fmaxf(0, fminf(1, y - y0)) * 256;

	return (mix_colors(mix_colors(get_img_color(img, x0, y0),
				get_img_color(img, x0 + 1, y0), part_x),
			mix_colors(get_img_color(img, x0, y0 + 1),
				get_img_color(img, x0 + 1, y0 + 1), part_x), part_y));
}
