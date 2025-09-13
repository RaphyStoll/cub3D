/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_enemies.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:39:16 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 17:24:51 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_enemies(t_data *data)
{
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
	}
}
