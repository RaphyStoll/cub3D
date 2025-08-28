/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_doors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 19:49:15 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 19:49:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_doors(t_data *data)
{
	int	i;

	data->door_count = 0;
	i = 0;
	while (i < MAX_DOORS)
	{
		data->doors[i].x = 0;
		data->doors[i].y = 0;
		data->doors[i].state = DOOR_CLOSED;
		data->doors[i].open_percentage = 0.0;
		data->doors[i].timer = 0;
		data->doors[i].door_type = DEFAULT_DOOR_TYPE;
		data->doors[i].player_side = 0;
		i++;
	}
	if (data->debug_mode)
	{
		if (DEFAULT_DOOR_TYPE == DOOR_TYPE_SLIDING)
			printf_debug("Door system initialized with \
				default type: Sliding\n");
		else
			print_debug("Door system initialized \
				with default type: Double-hinged\n");
	}
}
