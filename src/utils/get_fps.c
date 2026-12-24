/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_fps.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:59:05 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 16:59:23 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// une fois par image : le son des pas et des ennemis suit cette horloge
void	calculate_fps(t_data *data)
{
	const unsigned long	current_time = get_time_in_ms();
	const unsigned long	frame_time = current_time - data->last_frame_time;

	if (data->last_frame_time != 0 && frame_time > 0)
	{
		if (data->fps == 0.0)
			data->fps = 1000.0 / frame_time;
		data->fps += (1000.0 / frame_time - data->fps) * FPS_SMOOTHING;
	}
	data->last_frame_time = current_time;
}
