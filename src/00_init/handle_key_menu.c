/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key_menu.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:55 by blucken           #+#    #+#             */
/*   Updated: 2025/11/27 13:19:34 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"

static void	move_key(const int keycode, t_data *data);
static void	arrow_keys(const int keycode, t_data *data);
static void	select_key(const int keycode, t_data *data);
static void	config_key_debug(const int keycode, t_data *data);

int	handle_key_menu(const int keycode, t_data *data)
{
	if (DEBUG_MODE && DEBUG_KEY)
		ft_printf("keycode :%d\n", keycode);
	if (keycode == KEY_ESC)
		exit_handler(data);
	if (data->waiting.hinted)
		update_menu_display(data, data->menu.current_state);
	start_waiting(data);
	move_key(keycode, data);
	arrow_keys(keycode, data);
	select_key(keycode, data);
	config_key_debug(keycode, data);
	return (0);
}

static void	select_key(const int keycode, t_data *data)
{
	if (keycode == KEY_ENTER)
		valid_menu_choice(data);
	else if (keycode == KEY_E)
		valid_menu_choice(data);
}

static void	move_key(const int keycode, t_data *data)
{
	if (keycode == KEY_W)
	{
		if (data->state == MENU)
			select_menu(data, UP);
	}
	else if (keycode == KEY_S)
	{
		if (data->state == MENU)
			select_menu(data, DOWN);
	}
}

static void	arrow_keys(const int keycode, t_data *data)
{
	if (keycode == KEY_UP)
	{
		if (data->state == MENU)
			select_menu(data, UP);
		data->keys.w = true;
	}
	else if (keycode == KEY_DOWN)
	{
		if (data->state == MENU)
			select_menu(data, DOWN);
		data->keys.s = true;
	}
}

static void	config_key_debug(const int keycode, t_data *data)
{
	if (DEBUG_MODE == 1)
	{
		if (keycode == KEY_B)
		{
			cleanup(data);
			exit(1);
		}
	}
}
