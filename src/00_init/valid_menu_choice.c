/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_menu_choice.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 15:59:39 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 12:15:02 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	menu_chose(t_data *data);

void	valid_menu_choice(t_data *data)
{
	if (!data)
		return ;
	if (data->state == MENU)
		menu_chose(data);
	state_machine(data);
}

static void	menu_chose(t_data *data)
{
	if (data->state != MENU)
		return ;
	if (data->menu.current_state == START_HOVER)
	{
		data->state = GAME;
		if (data->map_count > 1)
			data->state = SELECT;
	}
	else if (data->menu.current_state == OPTION_HOVER)
		data->state = OPTION;
	else if (data->menu.current_state == EXIT_HOVER)
		data->state = EXIT;
}
