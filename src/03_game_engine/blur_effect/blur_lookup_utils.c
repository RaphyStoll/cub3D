/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_lookup_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:04:26 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 20:04:27 by blucken          ###   ########.fr       */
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
}

void	cleanup_blur_lookup(t_data *data)
{
	if (data->blur_lookup.sqrt_table)
	{
		free(data->blur_lookup.sqrt_table);
		data->blur_lookup.sqrt_table = NULL;
	}
}
