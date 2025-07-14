/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:33:14 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/14 22:19:59 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

static void	move_key(const int keycode, t_data *data);
static void	arrow_keys(const int keycode, t_data *data);
static void	player_action_key(const int keycode, t_data *data);
static void	other_key(const int keycode, t_data *data);
static void	increment_current_algo(t_data *data);

/**
 * @brief Handles key press events from the user and updates the keys structure
 * 
 * @param keycode number of the pressed key
 * @param data game data structure
 * @return int default value
 */

int	handle_key(const int keycode, t_data *data)
{
	move_key(keycode, data);
	arrow_keys(keycode, data);
	player_action_key(keycode, data);
	other_key(keycode, data);
	if (keycode == KEY_ESC)
		exit_handler(data);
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

static void	other_key(const int keycode, t_data *data)
{
	if (keycode == KEY_TAB)
		data->keys.tab = true;
	else if (keycode == KEY_M)
	{
		data->keys.m = true;
		data->minimap_enabled = !data->minimap_enabled;
	}
	else if (keycode == KEY_E)
		data->keys.e = true;
	else if (keycode == KEY_V)
		data->keys.v = true;
	else if (keycode == KEY_7)
		set_blur_params(data, data->blur_radius, data->blur_gradient - 0.05);
	else if (keycode == KEY_8)
		set_blur_params(data, data->blur_radius, data->blur_gradient + 0.05);
	else if (keycode == KEY_9)
		set_blur_params(data, data->blur_radius - 0.05, data->blur_gradient);
	else if (keycode == KEY_0)
		set_blur_params(data, data->blur_radius + 0.05, data->blur_gradient);
	else if (keycode == KEY_P)
		increment_current_algo(data);	
	else if (keycode == KEY_L)
		data->aa.config.enabled = !data->aa.config.enabled;
}

static void	increment_current_algo(t_data *data)
{
	data->aa.stats.current_algo += 1;
	if (data->aa.stats.current_algo == AA_OVERFLOW)
		data->aa.stats.current_algo = 0;
}