/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_lookup_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:33:22 by blucken           #+#    #+#             */
/*   Updated: 2025/11/24 16:17:18 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_blur_lookup(t_data *data)
{
	int		i;
	double	value;

	data->blur_lookup.table_size = BLUR_LOOKUP_SIZE;
	data->blur_lookup.sqrt_table = malloc(sizeof(double) * BLUR_LOOKUP_SIZE);
	if (!data->blur_lookup.sqrt_table)
		return ;
	data->blur_lookup.scale_factor = 1000000.0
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
