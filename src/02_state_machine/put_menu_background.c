/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_menu_background.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 19:16:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 19:35:35 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	draw_img(t_data *data, t_img *img, int x, int y);
static bool	ensure_menu_buffer(t_data *data);
static void fill_background_gradient(t_img *dst);

bool	put_menu_background(t_data *data)
{
	if (!ensure_menu_buffer(data))
		return (false);
	fill_background_gradient(&data->menu.background);
	return (draw_img(data, &data->menu.background, 0, 0));
}

static bool	draw_img(t_data *data, t_img *img, int x, int y)
{
	if (!data || !data->mlx || !data->win || !img || !img->img)
		return (false);
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
	return (true);
}

static bool	ensure_menu_buffer(t_data *data)
{
	if (!data || !data->mlx)
		return (false);
	if (data->menu.background.img
		&& data->menu.background.width == WIN_WIDTH
		&& data->menu.background.height == WIN_HEIGHT
		&& data->menu.background.addr)
		return (true);
	if (data->menu.background.img)
		mlx_destroy_image(data->mlx, data->menu.background.img);
	data->menu.background.img = mlx_new_image(data->mlx,
			WIN_WIDTH, WIN_HEIGHT);
	if (!data->menu.background.img)
		return (false);
	data->menu.background.addr = mlx_get_data_addr(
		data->menu.background.img,
		&data->menu.background.bits_per_pixel,
		&data->menu.background.line_length,
		&data->menu.background.endian);
	data->menu.background.width = WIN_WIDTH;
	data->menu.background.height = WIN_HEIGHT;
	return (data->menu.background.addr != NULL);
}

static void fill_background_gradient(t_img *dst)
{
	int y;
	int x;
	int color;

	if (!dst || !dst->addr)
		return ;
	color = 0xFFFFFF;
	y = 0;
	while (y < dst->height)
	{
		x = 0;
		while (x < dst->width)
		{
			put_pixel(dst, x, y, color);
			x++;
		}
		y++;
	}
}
