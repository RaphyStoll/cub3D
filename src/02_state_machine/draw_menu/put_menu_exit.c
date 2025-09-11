/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_menu_exit.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:19:53 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 00:21:37 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	draw_img(t_data *data, t_img *img, int x, int y);

bool	put_menu_exit_button(t_data *data)
{
	return (draw_img(data, &data->menu.exit_button, data->menu.exit_x,
			data->menu.exit_y));
}

bool	put_menu_exit_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.exit_button_hover, data->menu.exit_x,
			data->menu.exit_y));
}

static bool	draw_img(t_data *data, t_img *img, int x, int y)
{
	if (!data || !data->mlx || !data->win || !img || !img->img)
		return (false);
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
	return (true);
}
