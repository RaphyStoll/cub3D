/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_doors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:33:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:38:51 by blucken          ###   ########.fr       */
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
		i++;
	}
}
