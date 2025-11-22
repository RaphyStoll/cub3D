/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_sound.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 21:30:00 by blucken           #+#    #+#             */
/*   Updated: 2025/11/22 16:10:33 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "config.h"

static bool		audio_ready(t_data *data, int door_index);
static int		door_sound_buffer(t_data *data, bool closing);
static float	door_sound_volume(bool closing);

void	play_door_sound(t_data *data, bool closing, int door_index)
{
	t_sound_one_shot_args	args;
	t_door					*door;
	int						buffer;

	if (!audio_ready(data, door_index))
		return ;
	buffer = door_sound_buffer(data, closing);
	if (buffer <= 0)
		return ;
	door = &data->doors[door_index];
	args.buffer_id = buffer;
	args.volume = door_sound_volume(closing);
	args.is_3d = true;
	args.x = (float)door->x;
	args.y = (float)door->y;
	args.z = 0.0f;
	args.out_src = NULL;
	sound_play_one_shot(data, args);
}

static bool	audio_ready(t_data *data, int door_index)
{
	if (!data || !data->audio_initialized || !data->sounds.sound_enable)
		return (false);
	if (door_index < 0 || door_index >= data->door_count)
		return (false);
	return (true);
}

static int	door_sound_buffer(t_data *data, bool closing)
{
	if (closing)
		return (data->sounds.door_closing);
	return (data->sounds.door_opening);
}

static float	door_sound_volume(bool closing)
{
	if (closing)
		return (VOLUME_CLOSING_DOOR);
	return (VOLUME_OPENING_DOOR);
}
