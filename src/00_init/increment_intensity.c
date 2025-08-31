/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   increment_intensity.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2028/08/20 14:12:00 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:44:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	increment_intensity(t_data *data)
{
	if (data->aa.config.intensity < 5)
		data->aa.config.intensity++;
	else
		data->aa.config.intensity = 1;
}
