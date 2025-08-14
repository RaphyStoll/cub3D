/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_toggle_all_sounds.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:12:33 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/14 20:33:13 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	game_toggle_all_sounds(t_data *data)
{
	static bool	sounds_enabled;

	sounds_enabled = true;
	if (!data || !data->audio_initialized)
		return (false);
	if (sounds_enabled)
	{
		audio_stop_all_sources(&data->audio_system);
		printf_debug("All sounds stopped (P key pressed)\n");
		sounds_enabled = false;
	}
	else
	{
		game_start_intro_music(data);
		printf_debug("Sounds re-enabled (P key pressed)\n");
		sounds_enabled = true;
	}
	return (true);
}
