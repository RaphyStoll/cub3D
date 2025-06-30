/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_doors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:33:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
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
	}
}
