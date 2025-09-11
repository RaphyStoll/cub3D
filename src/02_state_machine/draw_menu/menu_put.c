/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_put.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 16:10:00 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:04:54 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	update_menu_display(t_data *data, int new_state)
{
	if (!data)
		return (false);
	put_menu_background(data);
	put_menu_title(data);
	if (new_state == START_HOVER)
		put_menu_start_button_hover(data);
	else
		put_menu_start_button(data);
	if (new_state == OPTION_HOVER)
		put_menu_option_button_hover(data);
	else
		put_menu_option_button(data);
	if (new_state == EXIT_HOVER)
		put_menu_exit_button_hover(data);
	else
		put_menu_exit_button(data);
	return (true);
}

bool	update_menu_display_optimized(t_data *data, int old_state, int new_state)
{
	if (!data || old_state == new_state)
		return (false);


	if (old_state == START_HOVER || new_state == START_HOVER)
	{
		if (new_state == START_HOVER)
			put_menu_start_button_hover(data);
		else
			put_menu_start_button(data);
	}

	if (old_state == OPTION_HOVER || new_state == OPTION_HOVER)
	{
		if (new_state == OPTION_HOVER)
			put_menu_option_button_hover(data);
		else
			put_menu_option_button(data);
	}

	if (old_state == EXIT_HOVER || new_state == EXIT_HOVER)
	{
		if (new_state == EXIT_HOVER)
			put_menu_exit_button_hover(data);
		else
			put_menu_exit_button(data);
	}

	return (true);
}