/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_doors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: copilot <copilot@local>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 19:30:00 by copilot           #+#    #+#             */
/*   Updated: 2025/10/27 19:30:00 by copilot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* How much the door opens/closes per frame. Tunable. */
#define DOOR_ANIM_STEP 0.08

void	update_doors(t_data *data)
{
    int i;

    if (!data)
        return ;
    i = 0;
    while (i < data->door_count)
    {
        if (data->doors[i].state == DOOR_OPENING)
        {
            data->doors[i].open_percentage += DOOR_ANIM_STEP;
            if (data->doors[i].open_percentage >= 1.0)
            {
                data->doors[i].open_percentage = 1.0;
                data->doors[i].state = DOOR_OPEN;
            }
        }
        else if (data->doors[i].state == DOOR_CLOSING)
        {
            data->doors[i].open_percentage -= DOOR_ANIM_STEP;
            if (data->doors[i].open_percentage <= 0.0)
            {
                data->doors[i].open_percentage = 0.0;
                data->doors[i].state = DOOR_CLOSED;
            }
        }
        /* clamp just in case */
        if (data->doors[i].open_percentage < 0.0)
            data->doors[i].open_percentage = 0.0;
        if (data->doors[i].open_percentage > 1.0)
            data->doors[i].open_percentage = 1.0;
        i++;
    }
}
