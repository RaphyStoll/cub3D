/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:48:20 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 18:05:39 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	load_hover(t_data *data);
static bool	load_options_img(t_data *data);
static bool	scale_menu(t_data *data);

bool	load_menu(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return (false);
	if (!load_image(&data->menu.background, "assets/ui/menu/Background.xpm",
			data))
		return (false);
	if (!load_image(&data->menu.title, "assets/ui/menu/Title.xpm", data))
		return (false);
	if (!load_image(&data->menu.start_button, "assets/ui/menu/Start.xpm", data))
		return (false);
	if (!load_image(&data->menu.option_button, "assets/ui/menu/Option.xpm",
			data))
		return (false);
	if (!load_image(&data->menu.exit_button, "assets/ui/menu/Exit.xpm", data))
		return (false);
	load_hover(data);
	if (!load_options_img(data))
		return (false);
	return (scale_menu(data));
}

static bool	load_options_img(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return (false);
	if (!load_image(&data->menu.option_menu1, "assets/ui/options/Option_v1.xpm",
			data))
		return (printf("Error loading Option_v1.xpm\n"), false);
	if (!load_image(&data->menu.option_menu2, "assets/ui/options/Option_v2.xpm",
			data))
		return (printf("Error loading Option_v2.xpm\n"), false);
	return (true);
}

static bool	load_hover(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return (false);
	if (!load_image(&data->menu.start_button_hover,
			"assets/ui/menu/Start_Hover.xpm", data))
		return (false);
	if (!load_image(&data->menu.option_button_hover,
			"assets/ui/menu/Option_Hover.xpm", data))
		return (false);
	if (!load_image(&data->menu.exit_button_hover,
			"assets/ui/menu/Exit_Hover.xpm", data))
		return (false);
	return (true);
}

static bool	scale_menu(t_data *data)
{
	const double	ratio = fit_ratio(MENU_DESIGN_WIDTH, MENU_DESIGN_HEIGHT);
	t_menu *const	m = &data->menu;

	return (scale_image(data, &m->title, ratio)
		&& scale_image(data, &m->start_button, ratio)
		&& scale_image(data, &m->start_button_hover, ratio)
		&& scale_image(data, &m->option_button, ratio)
		&& scale_image(data, &m->option_button_hover, ratio)
		&& scale_image(data, &m->exit_button, ratio)
		&& scale_image(data, &m->exit_button_hover, ratio)
		&& scale_image(data, &m->option_menu1,
			fit_ratio(m->option_menu1.width, m->option_menu1.height))
		&& scale_image(data, &m->option_menu2,
			fit_ratio(m->option_menu2.width, m->option_menu2.height)));
}
