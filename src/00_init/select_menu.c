/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_menu.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 16:04:03 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 16:04:04 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void select_menu(t_data *data, bool up_or_down)
{
	if (up_or_down == UP)
	{
		if (data->menu.current_state == START_HOVER)
			data->menu.current_state = EXIT_HOVER;
		else if (data->menu.current_state == OPTION_HOVER)
			data->menu.current_state = START_HOVER;
		else if (data->menu.current_state == EXIT_HOVER)
			data->menu.current_state = OPTION_HOVER;
	}
	else if (up_or_down == DOWN)
	{
		if (data->menu.current_state == START_HOVER)
			data->menu.current_state = OPTION_HOVER;
		else if (data->menu.current_state == OPTION_HOVER)
			data->menu.current_state = EXIT_HOVER;
		else if (data->menu.current_state == EXIT_HOVER)
			data->menu.current_state = START_HOVER;
	}
	state_machine(data);
}