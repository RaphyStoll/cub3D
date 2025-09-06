/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_openal_buffer.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 01:03:45 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:38:02 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

bool	create_openal_buffer(t_buffer_data *buf_data)
{
	ALenum	error;
	int		i;

	printf_debug("Creating OpenAL buffer: format=%d, size=%d, freq=%d\n",
		buf_data->format, buf_data->size, buf_data->frequency);
	printf_debug("Audio buffer first 32 bytes (hex): ");
	i = -1;
	while (i++, i < 32 && i < buf_data->size)
		printf_debug("%02x ", ((unsigned char *)buf_data->audio_data)[i]);
	print_debug("\n");
	debug_dump_pcm16(buf_data);
	alBufferData(buf_data->buffer_id, buf_data->format, buf_data->audio_data,
		buf_data->size, buf_data->frequency);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		printf_debug("Error uploading audio data: %s\n",
			audio_get_error_string(error));
		printf_debug("Buffer details: format=%d, size=%d, freq=%d\n",
			buf_data->format, buf_data->size, buf_data->frequency);
		alDeleteBuffers(1, &buf_data->buffer_id);
		return (false);
	}
	return (true);
}
