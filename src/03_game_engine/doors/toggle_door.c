/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   toggle_door.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 21:30:00 by blucken           #+#    #+#             */
/*   Updated: 2025/11/05 14:55:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	start_closing(t_data *data, t_door *door, int index);
static bool	door_is_open(t_door *door);
static bool	door_is_closed(t_door *door);
static void	start_opening(t_data *data, t_door *door, int index);

void	toggle_door(t_data *data)
{
	int		door_index;
	t_door	*door;

	if (!data)
		return ;
	door_index = -1;
	if (!is_adjacent_to_door(data, &door_index))
		return ;
	door = &data->doors[door_index];
	if (!door || door->state == DOOR_OPENING || door->state == DOOR_CLOSING)
		return ;
	if (door_is_open(door))
		start_closing(data, door, door_index);
	else if (door_is_closed(door))
		start_opening(data, door, door_index);
}

static bool	door_is_open(t_door *door)
{
	if (!door)
		return (false);
	return (door->state == DOOR_OPEN || door->open_percentage >= 0.99);
}

static bool	door_is_closed(t_door *door)
{
	if (!door)
		return (false);
	return (door->state == DOOR_CLOSED || door->open_percentage <= 0.01);
}

static void	start_opening(t_data *data, t_door *door, int index)
{
	door->state = DOOR_OPENING;
	door->timer = 0;
	play_door_sound(data, false, index);
}

static void	start_closing(t_data *data, t_door *door, int index)
{
	door->state = DOOR_CLOSING;
	door->timer = 0;
	play_door_sound(data, true, index);
}
