/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_openal_buffer.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 01:03:45 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 01:30:51 by raphalme         ###   ########.fr       */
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

	ft_dprintf(1, "Creating OpenAL buffer: format=%d, size=%d, freq=%d\n",
		buf_data->format, buf_data->size, buf_data->frequency);
	ft_dprintf(1, "Audio buffer first 32 bytes (hex): ");
	i = -1;
	while (i++, i < 32 && i < buf_data->size)
		ft_dprintf(1, "%02x ", ((unsigned char *)buf_data->audio_data)[i]);
	ft_dprintf(1, "\n");
	debug_dump_pcm16(buf_data);
	alBufferData(buf_data->buffer_id, buf_data->format, buf_data->audio_data,
		buf_data->size, buf_data->frequency);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		ft_dprintf(2, "Error uploading audio data: %s\n",
			audio_get_error_string(error));
		ft_dprintf(2, "Buffer details: format=%d, size=%d, freq=%d\n",
			buf_data->format, buf_data->size, buf_data->frequency);
		alDeleteBuffers(1, &buf_data->buffer_id);
		return (false);
	}
	return (true);
}
