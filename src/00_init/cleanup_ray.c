/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_ray.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:44:57 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:44:59 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "types.h"
#include <stdlib.h>

void	cleanup_ray(t_data *data)
{
	if (data->ray)
	{
		free(data->ray);
		data->ray = NULL;
	}
}
