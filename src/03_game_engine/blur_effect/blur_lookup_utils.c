/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_lookup_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:33:22 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 11:06:33 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_blur_lookup(t_data *data)
{
	int		i;
	double	value;
	double	max_distance_squared;

	data->blur_lookup.table_size = BLUR_LOOKUP_SIZE;
	data->blur_lookup.sqrt_table = malloc(sizeof(double) * BLUR_LOOKUP_SIZE);
	if (!data->blur_lookup.sqrt_table)
		return ;
	max_distance_squared = 1000000.0;
	data->blur_lookup.scale_factor = max_distance_squared
		/ (BLUR_LOOKUP_SIZE - 1);
	i = 0;
	while (i < BLUR_LOOKUP_SIZE)
	{
		value = i * data->blur_lookup.scale_factor;
		data->blur_lookup.sqrt_table[i] = sqrt(value);
		i++;
	}
	printf_debug("\n=== SQRT lookup filled ===");
}

void	cleanup_blur_lookup(t_data *data)
{
	if (data->blur_lookup.sqrt_table)
	{
		safe_free((void **)&data->blur_lookup.sqrt_table);
		data->blur_lookup.sqrt_table = NULL;
	}
}
