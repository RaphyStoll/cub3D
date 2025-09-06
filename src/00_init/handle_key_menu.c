/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key_menu.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:55 by blucken           #+#    #+#             */
/*   Updated: 2025/09/07 00:04:31 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"
# define UP 0
# define DOWN 1

static void	move_key(const int keycode, t_data *data);
static void	arrow_keys(const int keycode, t_data *data);
static void	select_key(const int keycode, t_data *data);

int	handle_key_menu(const int keycode, t_data *data)
{
	if (DEBUG_MODE && DEBUG_KEY)
		ft_printf("keycode :%d\n", keycode);
	if (keycode == KEY_ESC)
		exit_handler(data);
	move_key(keycode, data);
	arrow_keys(keycode, data);
	select_key(keycode, data);
	return (0);
}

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

static void	select_key(const int keycode, t_data *data)
{
	if (keycode == KEY_ENTER)
		data->keys.enter = true;
	else if (keycode == KEY_E)
		data->keys.enter = true;
}

static void	move_key(const int keycode, t_data *data)
{
	if (keycode == KEY_W)
	{
		if (data->state == MENU)
		select_menu(data, UP);
		data->keys.w = true;
	}
	else if (keycode == KEY_S)
	{
		if (data->state == MENU)
			select_menu(data, DOWN);
		data->keys.s = true;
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
