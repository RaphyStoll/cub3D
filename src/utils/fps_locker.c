/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fps_locker.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:57:56 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 16:58:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub3d.h"

bool	fps_locker(void)
{
	static unsigned long	last_frame_time = 0;
	unsigned long			current_time;
	const unsigned long		target_frame_time = 1000 / FPS_MAX;

	current_time = get_time_in_ms();
	if (last_frame_time == 0)
	{
		last_frame_time = current_time;
		return (true);
	}
	if (current_time - last_frame_time < target_frame_time)
		return (false);
	last_frame_time = current_time;
	return (true);
}
