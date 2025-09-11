/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 01:25:50 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:26:24 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	game_without_sound(t_data *data);
static void	game_with_sound(t_data *data);

int	parse_sound(t_data *data, char *file_path)
{
	data->sounds.sound_enable = -1;
	if (!extract_sound_data(data, file_path) && data->sounds.sound_enable == -1)
		return (ft_dprintf(STDERR_FILENO, ERROR_SOUND_PARSING), 1);
	if (data->sounds.sound_enable)
		game_with_sound(data);
	else
		game_without_sound(data);
	return (0);
}

static void	game_with_sound(t_data *data)
{
	if (!game_audio_init(data))
	{
		print_debug("Error: audio init failed, disabling sounds\n");
		game_without_sound(data);
		return ;
	}
	if (!load_all_sounds(data))
	{
		print_debug("Error: loading sounds failed, disabling sounds\n");
		game_without_sound(data);
		return ;
	}
}

static void	game_without_sound(t_data *data)
{
	data->sounds.path = NULL;
	data->sounds.ambient = 0;
	data->sounds.menu = 0;
	data->sounds.game_over = 0;
	data->sounds.door_closing = 0;
	data->sounds.door_opening = 0;
	data->sounds.p_footsteps = 0;
	data->sounds.p_breathing_slow = 0;
	data->sounds.p_breathing_medium = 0;
	data->sounds.p_breathing_fast = 0;
	data->sounds.p_heart = 0;
	data->sounds.m_footsteps = 0;
	data->sounds.m_voices = 0;
	data->audio_initialized = false;
}
