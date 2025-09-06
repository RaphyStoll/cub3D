/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key_release_menu.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:33:17 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/09/06 17:02:29 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"

static void	move_key_release(const int keycode, t_data *data);
static void	arrow_keys_release(const int keycode, t_data *data);
static void	select_key_release(const int keycode, t_data *data);


int	handle_key_release_menu(const int keycode, t_data *data)
{
	move_key_release(keycode, data);
	arrow_keys_release(keycode, data);
	select_key_release(keycode, data);
	return (0);
}

static void	select_key_release(const int keycode, t_data *data)
{
	if (keycode == KEY_ENTER)
		data->keys.enter = false;
	else if (keycode == KEY_E)
		data->keys.e = false;
}
static void	move_key_release(const int keycode, t_data *data)
{
	if (keycode == KEY_W)
		data->keys.w = false;
	else if (keycode == KEY_S)
		data->keys.s = false;
}

static void	arrow_keys_release(const int keycode, t_data *data)
{
	if (keycode == KEY_UP)
		data->keys.w = false;
	else if (keycode == KEY_DOWN)
		data->keys.s = false;
}

