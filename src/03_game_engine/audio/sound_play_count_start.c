/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_play_count_start.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:30:52 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 12:59:13 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"
#include "AL/al.h"

static bool	set_src_and_play_once(t_data *d, int src_index, float volume);

bool	sound_play_count_start(t_data *d, t_sound_loops_counted_args a)
{
	int		src;

	if (!d || !d->audio_initialized)
		return (false);
	if (a.loops <= 0)
		return (false);
	src = audio_create_source(&d->audio_system, a.buffer_id, a.is_3d);
	if (src < 0)
		return (false);
	d->sounds.looper_src = src;
	d->sounds.looper_remaining = a.loops;
	d->sounds.looper_active = 1;
	return (set_src_and_play_once(d, src, a.volume));
}

static bool	set_src_and_play_once(t_data *d, int src_index, float volume)
{
	if (src_index < 0)
		return (false);
	d->audio_system.src->source_index = src_index;
	d->audio_system.src->volume = volume;
	d->audio_system.src->looping = false;
	d->audio_system.src->pitch = 1.0f;
	d->audio_system.src->playing = false;
	return (audio_play_source(&d->audio_system));
}
