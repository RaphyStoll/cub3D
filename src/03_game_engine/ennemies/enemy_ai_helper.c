/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_ai_helper.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 19:38:51 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/22 16:09:51 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	play_mob_cry(t_data *data)
{
	int	randed;

	randed = data->rand % 500;
	if (randed == 42)
	{
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.m_voices,
			.volume = VOLUME_MOB_CRY,
			.is_3d = false,
			.out_src = NULL});
	}
}

void	play_and_update_mob_footstep(t_data *data, t_sound_one_shot_args l,
		int index)
{
	l.volume = data->enemies[index].volume;
	sound_play_one_shot(data, l);
	data->enemies[index].last_time = data->last_frame_time;
	data->enemies[index].prev_value = 1;
}

double	calculate_enemi_dist(t_data *data, int index)
{
	return (sqrt(pow(data->player.pos_x + data->enemies[index].pos_x, 2)
			+ pow(data->player.pos_y + data->enemies[index].pos_y, 2)));
}

void	enemy_ai_update_all(t_data *data)
{
	int		i;

	i = 0;
	while (i < data->enemy_count)
	{
		enemy_ai_update_one(data, &data->enemies[i]);
		enemy_update_sound(data, i);
		i++;
	}
}

void	enemy_update_sound(t_data *data, int index)
{
	t_sound_one_shot_args	l;
	unsigned long			delta;
	int						randed;

	l.buffer_id = data->sounds.m_footsteps;
	l.is_3d = false;
	l.out_src = NULL;
	data->enemies[index].distance = calculate_enemi_dist(data, index);
	data->enemies[index].distance -= 4;
	data->enemies[index].volume = VOLUME_MOB_FOOTSTEPS
		* 1.0 / (float)data->enemies[index].distance;
	if (data->enemies[index].volume > 1.0)
		data->enemies[index].volume = 1.0;
	delta = data->last_frame_time
		- data->enemies[index].last_time;
	randed = data->rand % 500;
	if (data->enemies[index].distance <= 4)
	{
		if (randed == 42)
			play_mob_cry(data);
	}
	if (delta > 6000)
		play_and_update_mob_footstep(data, l, index);
}
