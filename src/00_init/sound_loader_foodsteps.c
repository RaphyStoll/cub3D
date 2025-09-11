/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_loader_foodsteps.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 10:18:34 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:24:34 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	check_load(t_data *data);
static bool	load_footsteps(t_data *data);

bool	load_footstep_sounds(t_data *data)
{
	if (!load_footsteps(data))
		return (false);
	if (!check_load(data))
		return (false);
	data->sounds.footstep_pool_size = 8;
	return (true);
}

static bool	load_footsteps(t_data *data)
{
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_1.wav",
			&data->sounds.footstep_pool[0], ERROR_LOAD_FOOTSTEP_POOL_1))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_2.wav",
			&data->sounds.footstep_pool[1], ERROR_LOAD_FOOTSTEP_POOL_2))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_3.wav",
			&data->sounds.footstep_pool[2], ERROR_LOAD_FOOTSTEP_POOL_3))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_4.wav",
			&data->sounds.footstep_pool[3], ERROR_LOAD_FOOTSTEP_POOL_4))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_5.wav",
			&data->sounds.footstep_pool[4], ERROR_LOAD_FOOTSTEP_POOL_5))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_6.wav",
			&data->sounds.footstep_pool[5], ERROR_LOAD_FOOTSTEP_POOL_6))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_7.wav",
			&data->sounds.footstep_pool[6], ERROR_LOAD_FOOTSTEP_POOL_7))
		return (false);
	if (!load_sound_rel(data, "/player/footsteps/Player_footsteps_8.wav",
			&data->sounds.footstep_pool[7], ERROR_LOAD_FOOTSTEP_POOL_8))
		return (false);
	return (true);
}

static bool	check_load(t_data *data)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		if (data->sounds.footstep_pool[i] < 0)
		{
			printf_debug("Error: Failed to load footstep sound %d\n", i + 1);
			return (false);
		}
		i++;
	}
	return (true);
}
