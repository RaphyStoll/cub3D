/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_enemies.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:39:16 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 17:11:50 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_enemies(t_data *data)
{
	if (data->enemies == NULL)
	{
		data->enemies = (t_enemy *)safe_malloc(sizeof(t_enemy)
				* data->max_enemies, data);
		if (data->enemies)
		{
			ft_memset(data->enemies, 0, sizeof(t_enemy) * data->max_enemies);
			printf_debug("Enemies array initialized with capacity for \
				%d enemies\n", data->max_enemies);
			// Alloue les états audio par ennemi côté t_sound
			data->sounds.mob_audio_size = data->max_enemies;
			data->sounds.m_step_accum = (float *)safe_malloc(sizeof(float) * data->max_enemies, data);
			data->sounds.m_footstep_cooldown = (int *)safe_malloc(sizeof(int) * data->max_enemies, data);
			data->sounds.m_voice_cooldown = (int *)safe_malloc(sizeof(int) * data->max_enemies, data);
			if (data->sounds.m_step_accum)
				ft_memset(data->sounds.m_step_accum, 0, sizeof(float) * data->max_enemies);
			if (data->sounds.m_footstep_cooldown)
				ft_memset(data->sounds.m_footstep_cooldown, 0, sizeof(int) * data->max_enemies);
			if (data->sounds.m_voice_cooldown)
				ft_memset(data->sounds.m_voice_cooldown, 0, sizeof(int) * data->max_enemies);
		}
	}
}
