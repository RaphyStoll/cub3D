/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_play_bpm.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:30:56 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/04 15:03:58 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"
#include "AL/al.h"
#include <math.h>

static void		heart_init_if_needed(t_data *d);
static float	heart_update_interval(t_data *d, float dt, float target_bpm);
static float	heart_gain_from_bpm(float bpm, float base_gain);
static void		heart_try_play(t_data *d, float gain);

bool	sound_play_bpm(t_data *d, float dt, float target_bpm)
{
	float	interval;
	float	base_gain;

	if (!d || !d->audio_initialized)
		return (false);
	heart_init_if_needed(d);
	interval = heart_update_interval(d, dt, target_bpm);
	if (d->sounds.heart_timer >= interval)
	{
		base_gain = d->audio_system.master_volume;
		if (base_gain < 0.1f)
			base_gain = 0.1f;
		else if (base_gain > 0.5f)
			base_gain = 0.5f;
		heart_try_play(d,
			heart_gain_from_bpm(d->sounds.heart_bpm, base_gain));
		d->sounds.heart_timer -= interval;
	}
	return (true);
}

static void	heart_init_if_needed(t_data *d)
{
	int		i;

	if (d->sounds.heart_pool_size > 0)
		return ;
	d->sounds.heart_pool_size = 2;
	i = 0;
	while (i < d->sounds.heart_pool_size)
	{
		d->sounds.heart_pool[i] = audio_create_source(&d->audio_system,
				d->sounds.p_heart, false);
		i++;
	}
	d->sounds.heart_bpm = 60.0f;
	d->sounds.heart_timer = 0.0f;
}

static float	heart_update_interval(t_data *d, float dt, float target_bpm)
{
	float	bpm;

	d->sounds.heart_bpm += (target_bpm - d->sounds.heart_bpm)
		* (1.0f - expf(-5.0f * dt));
	bpm = d->sounds.heart_bpm;
	if (bpm < 20.0f)
		bpm = 20.0f;
	else if (bpm > 220.0f)
		bpm = 220.0f;
	d->sounds.heart_bpm = bpm;
	d->sounds.heart_timer += dt;
	return (60.0f / bpm);
}

static float	heart_gain_from_bpm(float bpm, float base_gain)
{
	float	gain;

	gain = base_gain + (bpm - 60.0f) * 0.0015f;
	if (gain < 0.1f)
		gain = 0.1f;
	else if (gain > 0.5f)
		gain = 0.5f;
	return (gain);
}

static void	heart_try_play(t_data *d, float gain)
{
	int		i;
	ALint	state;

	i = 0;
	while (i < d->sounds.heart_pool_size)
	{
		if (d->sounds.heart_pool[i] >= 0
			&& d->sounds.heart_pool[i] < d->audio_system.source_count)
		{
			alGetSourcei(
				d->audio_system.sources[d->sounds.heart_pool[i]].source_id,
				AL_SOURCE_STATE, &state);
			if (state != AL_PLAYING)
			{
				d->audio_system.src->source_index = d->sounds.heart_pool[i];
				d->audio_system.src->volume = gain;
				d->audio_system.src->looping = false;
				d->audio_system.src->pitch = 1.0f;
				audio_play_source(&d->audio_system);
				return ;
			}
		}
		i++;
	}
}
