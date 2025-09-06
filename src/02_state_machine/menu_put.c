/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_put.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 16:10:00 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 16:02:56 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	draw_img(t_data *data, t_img *img, int x, int y)
{
	if (!data || !data->mlx || !data->win || !img || !img->img)
		return (false);
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
	return (true);
}

bool	put_menu_background(t_data *data)
{
	return (draw_img(data, &data->menu.background,
		data->menu.bg_x, data->menu.bg_y));
}

bool	put_menu_title(t_data *data)
{
	return (draw_img(data, &data->menu.title,
		data->menu.title_x, data->menu.title_y));
}

bool	put_menu_start_button(t_data *data)
{
	return (draw_img(data, &data->menu.start_button,
		data->menu.start_x, data->menu.start_y));
}

bool	put_menu_start_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.start_button_hover,
		data->menu.start_x, data->menu.start_y));
}

bool	put_menu_option_button(t_data *data)
{
	return (draw_img(data, &data->menu.option_button,
		data->menu.option_x, data->menu.option_y));
}

bool	put_menu_option_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.option_button_hover,
		data->menu.option_x, data->menu.option_y));
}

bool	put_menu_exit_button(t_data *data)
{
	return (draw_img(data, &data->menu.exit_button,
		data->menu.exit_x, data->menu.exit_y));
}

bool	put_menu_exit_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.exit_button_hover,
		data->menu.exit_x, data->menu.exit_y));
}
