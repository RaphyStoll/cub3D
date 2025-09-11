/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_one_shot.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:31:01 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:33:43 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"

/*
 * BUG FIX: Avant, on mettait source_index = buffer_id (mauvais).
 * On doit utiliser l'index de source retourné par audio_create_source().
 * Sinon validate_source_index() échoue (slot pas encore créé) et
 * audio_play_source() ne joue rien => impression de "latence" jusqu'à
 * ce que suffisamment de sources soient créées.
 */
static bool	set_src_and_play_pos(t_data *d, t_sound_one_shot_args a,
		int src_index)
{
	if (src_index < 0)
		return (false);
	d->audio_system.src->source_index = src_index;
	d->audio_system.src->volume = a.volume;
	d->audio_system.src->looping = false;
	d->audio_system.src->pitch = 1.0f;
	d->audio_system.src->playing = false;
	d->audio_system.src->x = a.x;
	d->audio_system.src->y = a.y;
	d->audio_system.src->z = a.z;
	return (audio_play_source(&d->audio_system));
}

bool	sound_play_one_shot(t_data *d, t_sound_one_shot_args a)
{
	int	src;

	if (!d || !d->audio_initialized)
		return (false);
	src = audio_create_source(&d->audio_system, a.buffer_id, a.is_3d);
	if (a.out_src)
		*(a.out_src) = src;
	return (set_src_and_play_pos(d, a, src));
}
