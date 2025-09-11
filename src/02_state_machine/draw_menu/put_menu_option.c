/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_menu_option.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:19:01 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 00:21:33 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	draw_img(t_data *data, t_img *img, int x, int y);

bool	put_menu_option_button(t_data *data)
{
	return (draw_img(data, &data->menu.option_button, data->menu.option_x,
			data->menu.option_y));
}

bool	put_menu_option_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.option_button_hover, data->menu.option_x,
			data->menu.option_y));
}

static bool	draw_img(t_data *data, t_img *img, int x, int y)
{
	if (!data || !data->mlx || !data->win || !img || !img->img)
		return (false);
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
	return (true);
}
