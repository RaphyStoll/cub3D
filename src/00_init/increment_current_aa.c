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
	data->aa.config.type += 1;
	if (data->aa.config.type == AA_OVERFLOW)
		data->aa.config.type = 0;
	data->aa.stats.current_algo = data->aa.config.type;
	data->aa.config.enabled = true;
	announce_aa(data);
}
