/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_find_free_slot.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 00:58:40 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 01:04:45 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

/**
 * @brief Find a free slot in the audio buffer array
 * @param audio Pointer to the audio system
 * @return Free slot index, or -1 if no slot available
 * 
 * Searches for an available buffer slot in the audio system.
 * Returns the first free slot found or -1 if maximum capacity reached.
 */
int	buffer_find_free_slot(t_audio_system *audio)
{
	int	slot;

	if (!audio || !audio->initialized)
		return (-1);
	slot = 0;
	while (slot < audio->buffer_count && audio->buffers[slot].loaded)
		slot++;
	if (slot >= audio->max_buffers)
		return (-1);
	return (slot);
}
