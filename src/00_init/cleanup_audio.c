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

static void	cleanup_sounds(t_data *data);
static void	stop_all_sounds(t_data *data);
static void	cleanup_audio_system(t_data *data);
static void	reset_audio_state(t_data *data);

void    game_audio_cleanup(t_data *data)
{
    if (!data)
        return ;
    if (data->audio_initialized)
        stop_all_sounds(data);
    cleanup_sounds(data);
    cleanup_audio_system(data);
    reset_audio_state(data);
    printf_debug("Audio system fully cleaned up\n");
}

static void	stop_all_sounds(t_data *data)
{
	audio_stop_all_sources(&data->audio_system);
	printf_debug("Stopping all sounds\n");
}

static void	cleanup_sounds(t_data *data)
{
	if (!data)
        return;
    if (data->sounds.path)
    {
        free(data->sounds.path);
        data->sounds.path = NULL;
    }
    if (data->sounds.m_step_accum)
    {
        free(data->sounds.m_step_accum);
        data->sounds.m_step_accum = NULL;
    }
    if (data->sounds.m_footstep_cooldown)
    {
        free(data->sounds.m_footstep_cooldown);
        data->sounds.m_footstep_cooldown = NULL;
    }
    if (data->sounds.m_voice_cooldown)
    {
        free(data->sounds.m_voice_cooldown);
        data->sounds.m_voice_cooldown = NULL;
    }
}

static void	cleanup_audio_system(t_data *data)
{
	if (data->audio_initialized)
        audio_cleanup(&data->audio_system);
}

static void	reset_audio_state(t_data *data)
{
	if (data->audio_system.src)
	{
		free(data->audio_system.src);
		data->audio_system.src = NULL;
	}
	data->audio_initialized = false;
}
