/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gamplay_events.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 17:00:25 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 17:03:07 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	setup_random(t_data *data);

void	gameplay_events(t_data *data)
{
	setup_random(data);
	random_doors_opening(data);
}

static void	setup_random(t_data *data)
{
	srand(get_time_in_ms());
	data->rand = rand();
}
