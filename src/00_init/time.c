/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:13:10 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 14:13:15 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

unsigned long	get_fps(t_data *data)
{
	unsigned long	current_tv;
	unsigned long	fps;

	current_tv = get_time_in_ms();
	fps = 1000 / (current_tv - data->tv);
	data->tv = current_tv;
	return (fps);
}

time_t	get_time_in_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
