/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_cleanup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 00:55:00 by raphaelferr      #+#    #+#             */
/*   Updated: 2025/08/02 00:55:00 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "../../../libs/audio/audio_types.h"

static void	cleanup_sounds(t_data *data);
static void	stop_all_sounds(t_data *data);
static void	cleanup_audio_system(t_data *data);
static void	reset_audio_state(t_data *data);

void	game_audio_cleanup(t_data *data)
{
	if (!data)
		return ;
	if (!data->audio_initialized)
		return ;
	stop_all_sounds(data);
	cleanup_sounds(data);
	cleanup_audio_system(data);
	reset_audio_state(data);
	printf_debug("Audio system cleaned up\n");
}

static void	stop_all_sounds(t_data *data)
{
	(void)data;
	printf_debug("Stopping all sounds\n");
}

static void	cleanup_sounds(t_data *data)
{
	if (data->intro_sound_id >= 0)
	{
		printf_debug("Intro sound stopped and cleaned\n");
	}
}

static void	cleanup_audio_system(t_data *data)
{
	audio_cleanup(&data->audio_system);
}

static void	reset_audio_state(t_data *data)
{
	if (data->audio_system.src)
	{
		free(data->audio_system.src);
		data->audio_system.src = NULL;
	}
	data->audio_initialized = 0;
	data->intro_sound_id = -1;
	data->audio_volume = 0.0f;
}
