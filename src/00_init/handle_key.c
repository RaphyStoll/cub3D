/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:55 by blucken           #+#    #+#             */
/*   Updated: 2025/09/07 22:49:56 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"

static void	move_key(const int keycode, t_data *data);
static void	arrow_keys(const int keycode, t_data *data);
static void	player_action_key(const int keycode, t_data *data);

/**
 * @brief Handles key press events from the user and updates the keys structure
 * 
 * @param keycode number of the pressed key
 * @param data game data structure
 * @return int default value
 */

int	handle_key(const int keycode, t_data *data)
{
	printf("in handle_key\n");
	if (DEBUG_MODE && DEBUG_KEY)
		ft_printf("keycode :%d\n", keycode);
	if (keycode == KEY_ESC)
		exit_handler(data);
	move_key(keycode, data);
	arrow_keys(keycode, data);
	player_action_key(keycode, data);
	config_key(keycode, data);
	audio_key(keycode, data);
	return (0);
}

static void	move_key(const int keycode, t_data *data)
{
	if (keycode == KEY_W)
		data->keys.w = true;
	else if (keycode == KEY_A)
		data->keys.a = true;
	else if (keycode == KEY_S)
		data->keys.s = true;
	else if (keycode == KEY_D)
		data->keys.d = true;
}

static void	arrow_keys(const int keycode, t_data *data)
{
	if (keycode == KEY_UP)
		data->keys.w = true;
	else if (keycode == KEY_RIGHT)
		data->keys.right = true;
	else if (keycode == KEY_DOWN)
		data->keys.s = true;
	else if (keycode == KEY_LEFT)
		data->keys.left = true;
}

static void	player_action_key(const int keycode, t_data *data)
{
	if (keycode == KEY_SPACE)
		data->keys.space = true;
	else if (keycode == KEY_SHIFT)
		data->keys.shift = true;
}
