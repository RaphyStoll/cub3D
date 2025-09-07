/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_sources_stop.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:09:26 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:34:09 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio/audio.h"
#include <stdio.h>

static void	stop_all_active_sources(t_audio_system *audio);
static void	stop_single_source(t_sound_source *source);
static void	reset_source_state(t_sound_source *source);
static void	cleanup_source_buffers(t_sound_source *source);

int	audio_stop_all_sources(t_audio_system *audio)
{
	if (!audio || !audio->initialized)
		return (0);
	stop_all_active_sources(audio);
	print_debug("All audio sources stopped\n");
	return (1);
}

static void	stop_all_active_sources(t_audio_system *audio)
{
	int	i;

	if (!audio->sources || audio->source_count == 0)
		return ;
	i = 0;
	while (i < audio->source_count)
	{
		if (audio->sources[i].playing)
		{
			stop_single_source(&audio->sources[i]);
		}
		i++;
	}
}

static void	stop_single_source(t_sound_source *source)
{
	if (!source || source->source_id == 0)
		return ;
	alSourceStop(source->source_id);
	reset_source_state(source);
	cleanup_source_buffers(source);
}

static void	reset_source_state(t_sound_source *source)
{
	source->playing = false;
	source->looping = false;
	source->volume = 0.0f;
}

static void	cleanup_source_buffers(t_sound_source *source)
{
	ALint	buffers_queued;
	ALuint	buffer;

	alGetSourcei(source->source_id, AL_BUFFERS_QUEUED, &buffers_queued);
	while (buffers_queued > 0)
	{
		alSourceUnqueueBuffers(source->source_id, 1, &buffer);
		buffers_queued--;
	}
}
