/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_dead.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 14:12:55 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/27 13:14:37 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define YOUAREDEAD "assets/hospital/youaredead.xpm"

bool	prosses_dead(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return (false);
	if (data->player_is_dead == false)
	{
		data->player_is_dead = true;
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.game_over,
			.volume = VOLUME_GAME_OVER,
			.is_3d = false,
			.out_src = NULL});
		return (show_end_screen(data, YOUAREDEAD));
	}
	return (false);
}
