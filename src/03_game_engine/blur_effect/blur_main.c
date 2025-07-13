/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 02:03:10 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 12:43:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	apply_blur(t_data *data)
{
	double		radius;
	double		gradient;
	static bool	initialized;

	initialized = false;
	if (!data || !data->img.addr)
		return ;
	if (!initialized)
	{
		init_blur_params(data);
		initialized = true;
	}
	radius = data->blur_radius;
	gradient = data->blur_gradient;
	if (radius >= 0.95 && gradient >= 0.9)
		return ;
	if (need_filter_update(data, radius, gradient))
		update_blur_filter(data, radius, gradient);
	if (data->blur_filter && data->blur_filter->addr)
		merge_filter_with_image(data, data->blur_filter);
}
