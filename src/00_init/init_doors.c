/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_doors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:04:01 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 14:04:02 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_doors(t_data *data)
{
	int	i;

	data->door_count = 0;
	for (i = 0; i < MAX_DOORS; i++)
	{
		data->doors[i].x = 0;
		data->doors[i].y = 0;
		data->doors[i].state = DOOR_CLOSED;
		data->doors[i].open_percentage = 0.0;
		data->doors[i].timer = 0;
		data->doors[i].door_type = DEFAULT_DOOR_TYPE;
		data->doors[i].player_side = 0;
	}
	if (data->debug_mode)
		ft_printf("Door system initialized with default type: %s\n", 
			DEFAULT_DOOR_TYPE == DOOR_TYPE_SLIDING ? "Sliding" : "Double-hinged");
}
