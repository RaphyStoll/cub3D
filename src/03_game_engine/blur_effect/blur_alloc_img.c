/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_alloc_img.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:55:42 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:55:44 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_img	*allocate_filter_image(t_data *data)
{
	t_img	*filter;

	filter = malloc(sizeof(t_img));
	if (!filter)
		return (NULL);
	filter->img = mlx_new_image(data->mlx, data->img.width, data->img.height);
	if (!filter->img)
		return (safe_free((void **)&filter), NULL);
	filter->addr = mlx_get_data_addr(filter->img, &filter->bits_per_pixel,
			&filter->line_length, &filter->endian);
	filter->width = data->img.width;
	filter->height = data->img.height;
	return (filter);
}
