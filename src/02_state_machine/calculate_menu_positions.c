/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_menu_positions.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:14:25 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 00:16:09 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	img_h_or(const t_img *img, int def);
static int	img_w_or(const t_img *img, int def);
static int	center_x(int win_w, int img_w);

bool	calculate_menu_positions(t_data *data)
{
	int	gap;
	int	btn_h;

	if (!data || !data->mlx || !data->win)
		return (false);
	data->menu.bg_x = center_x(WIN_WIDTH,
			img_w_or(&data->menu.background, WIN_WIDTH));
	data->menu.bg_y = 0;
	data->menu.title_x = center_x(WIN_WIDTH, img_w_or(&data->menu.title, 512));
	gap = MENU_GAP * fit_ratio(MENU_DESIGN_WIDTH, MENU_DESIGN_HEIGHT);
	btn_h = img_h_or(&data->menu.start_button, 64);
	data->menu.start_x = center_x(WIN_WIDTH,
			img_w_or(&data->menu.start_button, 256));
	data->menu.title_y = (WIN_HEIGHT - img_h_or(&data->menu.title, 128)
			- 3 * (btn_h + gap)) / 2;
	data->menu.start_y = data->menu.title_y
		+ img_h_or(&data->menu.title, 128) + gap;
	data->menu.option_x = center_x(WIN_WIDTH,
			img_w_or(&data->menu.option_button, 256));
	data->menu.option_y = data->menu.start_y + btn_h + gap;
	data->menu.exit_x = center_x(WIN_WIDTH,
			img_w_or(&data->menu.exit_button, 256));
	data->menu.exit_y = data->menu.option_y + btn_h + gap;
	return (true);
}

static int	center_x(int win_w, int img_w)
{
	return ((win_w - img_w) / 2);
}

static int	img_w_or(const t_img *img, int def)
{
	if (img && img->img)
		return (img->width);
	return (def);
}

static int	img_h_or(const t_img *img, int def)
{
	if (img && img->img)
		return (img->height);
	return (def);
}
