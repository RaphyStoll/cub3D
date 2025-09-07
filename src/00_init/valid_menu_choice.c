/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_meun_choice.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 15:59:39 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 15:59:42 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void valid_menu_choice(t_data *data)
{
	if (data->state != MENU)
		return ;
	if (data->menu.current_state == START_HOVER)
		data->state = GAME;
	else if (data->menu.current_state == OPTION_HOVER)
		data->state = OPTION;
	else if (data->menu.current_state == EXIT_HOVER)
		data->state = EXIT;
	state_machine(data);
}