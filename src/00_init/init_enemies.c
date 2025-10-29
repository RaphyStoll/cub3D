/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_enemies.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:39:16 by blucken           #+#    #+#             */
/*   Updated: 2025/10/29 16:22:26 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_enemies(t_data *data)
{
	int	time;
	int	i;

	time = get_time_in_ms();
	i = 0;
	if (data->enemies == NULL)
	{
		data->enemies = (t_enemy *)safe_malloc(sizeof(t_enemy)
				* data->max_enemies, data);
		if (data->enemies)
		{
			ft_memset(data->enemies, 0, sizeof(t_enemy) * data->max_enemies);
			printf_debug("Enemies array initialized with capacity for \
				%d enemies\n", data->max_enemies);
		}
		ft_memset(&data->enemies->prev_value, -1, sizeof(int) * 8);
	}
	while (i < data->max_enemies)
	{
		data->enemies[i].last_time = time;
		i++;
	}
}
