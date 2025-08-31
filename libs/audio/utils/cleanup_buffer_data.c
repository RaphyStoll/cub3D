/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_buffer_data.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 01:02:15 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 01:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

void	cleanup_buffer_data(t_buffer_data *buf_data)
{
	if (buf_data->audio_data)
	{
		free(buf_data->audio_data);
		buf_data->audio_data = NULL;
	}
}
