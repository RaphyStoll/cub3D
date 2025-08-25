/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 23:59:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/10 14:25:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

/**
 * @brief Allocate memory for buffer data storage
 * @param buf_data Buffer data structure
 * @return true if successful, false otherwise
 */
bool	allocate_buffer_memory(t_buffer_data *buf_data)
{
	ALenum	error;

	alGenBuffers(1, &buf_data->buffer_id);
	error = alGetError();
	if (error != AL_NO_ERROR)
	{
		ft_dprintf(2, "Error generating audio buffer: %s\n",
			audio_get_error_string(error));
		return (false);
	}
	return (true);
}

