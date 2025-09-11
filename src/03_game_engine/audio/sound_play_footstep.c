/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_play_footstep.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 12:45:12 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:41:26 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdlib.h>
#include <time.h>

static bool	checker(t_data *d, int *n, int *seeded);

bool	sound_play_footstep(t_data *d, float base_volume)
{
	static int	seeded = 0;
	static int	last_idx = -1;
	int			n;
	int			idx;
	float		vol;

	if (!checker(d, &n, &seeded))
		return (false);
	idx = rand() % n;
	if (n > 1 && idx == last_idx)
		idx = (idx + 1) % n;
	last_idx = idx;
	vol = base_volume;
	vol *= (0.9f + (rand() / (float)RAND_MAX) * 0.2f);
	if (vol < 0.0f)
		vol = 0.0f;
	if (vol > 1.0f)
		vol = 1.0f;
	return (sound_play_one_shot(d,
			(t_sound_one_shot_args){.buffer_id = d->sounds.footstep_pool[idx],
			.volume = vol, .is_3d = false, .out_src = NULL}));
}

static bool	checker(t_data *d, int *n, int *seeded)
{
	if (!d || !d->audio_initialized)
		return (false);
	*n = d->sounds.footstep_pool_size;
	if (*n <= 0)
		return (false);
	if (!seeded)
	{
		srand((unsigned int)(time(NULL) ^ (uintptr_t)d));
		*seeded = 1;
	}
	return (true);
}
