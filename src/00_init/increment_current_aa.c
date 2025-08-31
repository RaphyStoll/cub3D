/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   increment_current_aa.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:37 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:54:39 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	increment_current_aa(t_data *data)
{
	data->aa.stats.current_algo += 1;
	if (data->aa.stats.current_algo == AA_OVERFLOW)
		data->aa.stats.current_algo = 0;
}
