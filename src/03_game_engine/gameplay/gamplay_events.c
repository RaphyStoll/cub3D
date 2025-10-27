/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gamplay_events.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 17:00:25 by blucken           #+#    #+#             */
/*   Updated: 2025/10/27 19:18:57 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	setup_random(t_data *data);

void	gameplay_events(t_data *data)
{
	setup_random(data);
	random_doors_opening(data);
	/* Progress any door animations requested by toggle/random events */
	update_doors(data);
}

static void	setup_random(t_data *data)
{
	srand(get_time_in_ms());
	data->rand = rand();
}
