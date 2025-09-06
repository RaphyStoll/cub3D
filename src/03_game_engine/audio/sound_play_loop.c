/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_play_loop.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:30:32 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 12:57:48 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"

static bool	set_src_and_play(t_data *d, int src_index, float volume);

bool	sound_play_loop(t_data *d, t_sound_loop_args args)
{
	int	src;

	if (!d || !d->audio_initialized)
		return (false);
	src = audio_create_source(&d->audio_system, args.buffer_id, args.is_3d);
	if (args.out_src)
		*(args.out_src) = src;
	return (set_src_and_play(d, src, args.volume));
}

static bool	set_src_and_play(t_data *d, int src_index, float volume)
{
	if (src_index < 0)
		return (false);
	d->audio_system.src->source_index = src_index;
	d->audio_system.src->volume = volume;
	d->audio_system.src->looping = true;
	d->audio_system.src->pitch = 1.0f;
	d->audio_system.src->playing = false;
	d->audio_system.src->x = 0.0f;
	d->audio_system.src->y = 0.0f;
	d->audio_system.src->z = 0.0f;
	return (audio_play_source(&d->audio_system));
}
