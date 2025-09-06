/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_play_count_update.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:30:38 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/04 15:04:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"
#include "AL/al.h"

static bool	is_source_playing_local(t_data *d, int source_index);

void	sound_play_count_update(t_data *d)
{
	int	idx;

	if (!d || !d->audio_initialized || !d->sounds.looper_active)
		return ;
	idx = d->sounds.looper_src;
	if (idx < 0 || idx >= d->audio_system.source_count)
		return ;
	if (!is_source_playing_local(d, idx))
	{
		if (d->sounds.looper_remaining > 1)
		{
			d->sounds.looper_remaining--;
			d->audio_system.src->source_index = idx;
			d->audio_system.src->playing = false;
			audio_play_source(&d->audio_system);
		}
		else
		{
			d->sounds.looper_active = 0;
		}
	}
}

static bool	is_source_playing_local(t_data *d, int source_index)
{
	ALint	state;
	ALuint	sid;

	if (source_index < 0 || source_index >= d->audio_system.source_count)
		return (false);
	sid = d->audio_system.sources[source_index].source_id;
	alGetSourcei(sid, AL_SOURCE_STATE, &state);
	if (state == AL_PLAYING)
		return (true);
	return (false);
}
