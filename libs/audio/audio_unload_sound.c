/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_unload_sound.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:15:35 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/16 17:16:21 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include "audio_utils.h"
#include "../../includes/utils.h"
#include <stdlib.h>

static void	cleanup_buffer_resources(t_sound_buffer *buffer);
static void	reset_buffer_state(t_sound_buffer *buffer);
static bool	validate_unload_params(t_audio_system *audio, int buffer_index);

void	audio_unload_sound(t_audio_system *audio, int buffer_index)
{
	t_sound_buffer	*buffer;

	if (!validate_unload_params(audio, buffer_index))
		return ;
	buffer = &audio->buffers[buffer_index];
	if (!buffer->loaded)
		return ;
	cleanup_buffer_resources(buffer);
	reset_buffer_state(buffer);
}

static bool	validate_unload_params(t_audio_system *audio, int buffer_index)
{
	if (!audio || !audio->initialized)
		return (false);
	if (buffer_index < 0 || buffer_index >= audio->buffer_count)
		return (false);
	return (true);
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
