/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key_option_menu.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 01:24:35 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:24:54 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	option_chose(t_data *data);
static void	select_key(const int keycode, t_data *data);

int	handle_key_option_menu(const int keycode, t_data *data)
{
	if (DEBUG_MODE && DEBUG_KEY)
		ft_printf("keycode :%d\n", keycode);
	if (keycode == KEY_ESC)
		exit_handler(data);
	select_key(keycode, data);
	return (0);
}

static void	select_key(const int keycode, t_data *data)
{
	if (keycode == KEY_ENTER)
		option_chose(data);
	else if (keycode == KEY_E)
		option_chose(data);
}

static void	option_chose(t_data *data)
{
	data->state = MENU;
	sound_stop_source(data, data->sounds.src_menu_select_option);
	data->menu.sounds_loaded = false;
	state_machine(data);
}
