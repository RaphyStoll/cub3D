

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_create_and_populate.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 00:46:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 00:46:26 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

/**
 * @brief Create and populate an OpenAL buffer with audio data
 * @param buf_data Buffer data structure containing all necessary information
 * @return true if successful, false otherwise
 * 
 * Creates an OpenAL buffer, uploads the audio data, and handles
 * error checking. All parameters are consolidated in buf_data structure.
 */
bool	buffer_create_and_populate(t_buffer_data *buf_data)
{
	if (!buf_data || !buf_data->audio_data)
		return (false);
	if (!allocate_buffer_memory(buf_data))
		return (false);
	if (!create_openal_buffer(buf_data))
	{
		cleanup_buffer_data(buf_data);
		return (false);
	}
	return (true);
}
