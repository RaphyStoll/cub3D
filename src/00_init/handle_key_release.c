/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key_release.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:33:17 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 18:56:21 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

static void move_key_release(const int keycode, t_data* data);
static void arrow_keys_release(const int keycode, t_data *data);
static void player_action_key_release(const int keycode, t_data *data);
static void other_key_release(const int keycode, t_data *data);

/**
 * @brief Handles key release events from the user and
 * updates the keys structure
 * 
 * @param keycode number of the released key
 * @param data game data structure
 * @return int default value
 */
int	handle_key_release(const int keycode, t_data *data)
{
	move_key_release(keycode, data);
	arrow_keys_release(keycode, data);
	player_action_key_release(keycode, data);
	other_key_release(keycode, data);
	

	return (0);
}

static void move_key_release(const int keycode, t_data* data)
{
	if (keycode == KEY_W)
		data->keys.w = false;
	else if (keycode == KEY_A)
		data->keys.a = false;
	else if (keycode == KEY_S)
		data->keys.s = false;
	else if (keycode == KEY_D)
		data->keys.d = false;
}

static void arrow_keys_release(const int keycode, t_data *data)
{
	if (keycode == KEY_UP)
		data->keys.w = false;
	else if (keycode == KEY_RIGHT)
		data->keys.right = false;
	else if (keycode == KEY_DOWN)
		data->keys.s = false;
	else if (keycode == KEY_LEFT)
		data->keys.left = false;
}

static void player_action_key_release(const int keycode, t_data *data)
{
	if (keycode == KEY_SPACE)
		data->keys.space = false;
	else if (keycode == KEY_SHIFT)
		data->keys.shift = false;
}

static void other_key_release(const int keycode, t_data *data)
{
	if (keycode == KEY_TAB)
		data->keys.tab = false;
	else if (keycode == KEY_M)
		data->keys.m = false;
	else if (keycode == KEY_E)
		data->keys.e = false;
	else if (keycode == KEY_V)
		data->keys.v = false;
}