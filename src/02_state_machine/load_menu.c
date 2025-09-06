/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:48:20 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 16:39:30 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	load_hover(t_data *data);
// use global load_image declared in cub3d.h

bool	load_menu(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return (false);
	if (!load_image(&data->menu.background, "assets/ui/menu/Background.xpm", data))
		return (false);
	if (!load_image(&data->menu.title, "assets/ui/menu/Title.xpm", data))
		return (false);
	if (!load_image(&data->menu.start_button, "assets/ui/menu/Start.xpm", data))
		return (false);
	if (!load_image(&data->menu.option_button, "assets/ui/menu/Option.xpm", data))
		return (false);
	if (!load_image(&data->menu.exit_button, "assets/ui/menu/Exit.xpm", data))
		return (false);
	load_hover(data);
	return (true);
}

static bool	load_hover(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return (false);
	if (!load_image(&data->menu.start_button_hover, "assets/ui/menu/Start_Hover.xpm", data))
		return (false);
	if (!load_image(&data->menu.option_button_hover, "assets/ui/menu/Option_Hover.xpm", data))
		return (false);
	if (!load_image(&data->menu.exit_button_hover, "assets/ui/menu/Exit_Hover.xpm", data))
		return (false);
	return (true);
}

// no local load_image here to avoid duplication