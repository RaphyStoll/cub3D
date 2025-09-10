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

void	calculate_fps(t_data *data)
{
	unsigned long	current_time;
	unsigned long	frame_time;

	current_time = get_time_in_ms();
	if (data->last_frame_time == 0)
		data->last_frame_time = current_time;
	frame_time = current_time - data->last_frame_time;
	if (frame_time > 0)
		data->fps = 1000.0 / frame_time;
	else
		data->fps = 0.0;
	data->last_frame_time = current_time;
}
