/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   max_sources_setup.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 00:39:21 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 00:39:30 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"

void	max_sources_setup(t_audio_system *audio)
{
	int	i;

	i = 0;
	while (i < audio->max_sources)
	{
		audio->sources[i].source_id = 0;
		audio->sources[i].in_use = false;
		audio->sources[i].playing = false;
		audio->sources[i].buffer_index = -1;
		i++;
	}
}
