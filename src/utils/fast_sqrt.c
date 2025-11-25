/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fast_sqrt.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:29:54 by blucken           #+#    #+#             */
/*   Updated: 2025/11/24 16:11:12 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	fast_sqrt(t_blur_lookup *lookup, double value)
{
	int		index;
	double	fraction;
	double	result;

	if (value <= 0.0)
		return (0.0);
	if (!lookup || !lookup->sqrt_table
		|| lookup->table_size <= 1 || lookup->scale_factor <= 0.0)
		return (sqrt(value));
	index = (int)(value / lookup->scale_factor);
	if (index >= lookup->table_size - 1)
		return (sqrt(value));
	fraction = (value / lookup->scale_factor) - index;
	result = lookup->sqrt_table[index]
		+ fraction * (lookup->sqrt_table[index + 1]
			- lookup->sqrt_table[index]);
	return (result);
}
