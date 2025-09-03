/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_controller.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:10:40 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/16 18:15:46 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	check_movement_sounds(t_data *data);
static void	check_ambient_sounds(t_data *data);
static void	check_game_events(t_data *data);

bool	game_audio_controller(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (false);
	check_intro_music(data);
	check_movement_sounds(data);
	check_ambient_sounds(data);
	check_game_events(data);
	return (true);
}

static void	check_movement_sounds(t_data *data)
{
	static double	last_x;
	static double	last_y;
	double			movement_threshold;

	last_x = 0.0;
	last_y = 0.0;
	movement_threshold = 0.05;
	if (fabs(data->player.pos_x - last_x) > movement_threshold
		|| fabs(data->player.pos_y - last_y) > movement_threshold)
	{
		printf_debug("Player movement detected - footsteps would play here\n");
		last_x = data->player.pos_x;
		last_y = data->player.pos_y;
	}
}

static void	check_ambient_sounds(t_data *data)
{
	static time_t	last_ambient_check;
	time_t			current_time;

	last_ambient_check = 0;
	current_time = get_time_in_ms();
	(void)data;
	if (current_time - last_ambient_check > 5000)
	{
		printf_debug("Ambient sound check - wind/atmosphere would play here\n");
		last_ambient_check = current_time;
	}
}

static void	check_game_events(t_data *data)
{
	if (data->enemies && data->enemy_count > 0)
		printf_debug("Enemies detected - combat music would trigger here\n");
}
