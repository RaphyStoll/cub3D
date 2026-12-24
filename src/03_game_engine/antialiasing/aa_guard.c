/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aa_guard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <time.h>

static void	use_cheaper_aa(t_data *data);

// horloge reelle : celle du jeu ralentit avec lui sur le web
unsigned long	get_real_time_us(void)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return (now.tv_sec * 1000000UL + now.tv_nsec / 1000);
}

const char	*aa_name(t_data *data)
{
	static const char	*names[] = {"BILINEAR", "BILINEAR SOBEL", "TRILINEAR",
		"FXAA", "FSAA", "MLAA", "SMAA", "MSAA 2X", "TAA", "MSAA 4X", "SSAA 2X",
		"CSAA"};

	if (!data->aa.config.enabled)
		return ("OFF");
	return (names[data->aa.stats.current_algo]);
}

// trop lent plusieurs images de suite, ou une fois enormement : on allege
void	aa_guard(t_data *data)
{
	t_stats *const	stats = &data->aa.stats;

	if (!data->aa.config.enabled || stats->frame_time_us <= AA_BUDGET_US)
	{
		stats->slow_frames = 0;
		return ;
	}
	stats->slow_frames++;
	if (stats->slow_frames >= AA_SLOW_FRAMES
		|| stats->frame_time_us > AA_BUDGET_US * 5)
		use_cheaper_aa(data);
}

static void	use_cheaper_aa(t_data *data)
{
	if (data->aa.stats.current_algo == BILINEAR)
		data->aa.config.enabled = false;
	data->aa.stats.current_algo = BILINEAR;
	announce_aa(data);
	data->aa.stats.too_slow = true;
}

void	announce_aa(t_data *data)
{
	data->aa.stats.slow_frames = 0;
	data->aa.stats.too_slow = false;
	data->aa.stats.notice_frames = AA_NOTICE_FRAMES;
	data->aa.config.taa.first_frame = true;
}
