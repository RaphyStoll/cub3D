/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_unload.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:13:27 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/16 18:11:34 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include "audio_utils.h"
#include "../../includes/utils.h"
#include <stdlib.h>

static void	cleanup_buffer_resources(t_sound_buffer *buffer);
static void	reset_buffer_state(t_sound_buffer *buffer);

void	audio_unload_all_sounds(t_audio_system *audio)
{
	int	i;

	if (!audio || !audio->initialized)
		return ;
	i = 0;
	while (i < audio->buffer_count)
	{
		if (audio->buffers[i].loaded)
			audio_unload_sound(audio, i);
		i++;
	}
	audio->buffer_count = 0;
}

static void	cleanup_buffer_resources(t_sound_buffer *buffer)
{
	alDeleteBuffers(1, &buffer->buffer_id);
	if (buffer->file_path)
	{
		free(buffer->file_path);
		buffer->file_path = NULL;
	}
}

static void	reset_buffer_state(t_sound_buffer *buffer)
{
	buffer->buffer_id = 0;
	buffer->loaded = false;
}
