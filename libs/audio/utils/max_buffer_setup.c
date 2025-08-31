/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   max_buffer_setup.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 00:38:05 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 00:38:26 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include <stdlib.h>

void	max_buffer_setup(t_audio_system *audio)
{
	int	i;

	i = 0;
	while (i < audio->max_buffers)
	{
		audio->buffers[i].buffer_id = 0;
		audio->buffers[i].loaded = false;
		audio->buffers[i].in_use = false;
		audio->buffers[i].file_path = NULL;
		i++;
	}
}
