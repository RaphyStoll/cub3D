/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_doors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 19:30:00 by blucken           #+#    #+#             */
/*   Updated: 2025/11/05 14:57:04 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	door_reach_open(t_door *door);
static void	door_reach_closed(t_door *door);
static void	update_door_state(t_door *door);

void	update_doors(t_data *data)
{
	int		index;

	if (!data)
		return ;
	index = 0;
	while (index < data->door_count)
	{
		update_door_state(&data->doors[index]);
		index++;
	}
}

static void	door_reach_open(t_door *door)
{
	door->open_percentage = 1.0;
	door->state = DOOR_OPEN;
}

static void	door_reach_closed(t_door *door)
{
	door->open_percentage = 0.0;
	door->state = DOOR_CLOSED;
}

static void	update_door_state(t_door *door)
{
	if (door->state == DOOR_OPENING)
	{
		door->open_percentage += DOOR_ANIM_STEP;
		if (door->open_percentage >= 1.0)
			door_reach_open(door);
	}
	else if (door->state == DOOR_CLOSING)
	{
		door->open_percentage -= DOOR_ANIM_STEP;
		if (door->open_percentage <= 0.0)
			door_reach_closed(door);
	}
	if (door->open_percentage < 0.0)
		door->open_percentage = 0.0;
	if (door->open_percentage > 1.0)
		door->open_percentage = 1.0;
}
