/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_filter_create.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:31:39 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 18:32:11 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_blur_calc(t_data *data, t_img *filter, double gradient,
				t_blur_calc *calc);

t_img	*create_blur_filter(t_data *data, double radius, double gradient)
{
	t_img		*filter;
	t_blur_calc	calc;
	int			y;
	int			x;

	filter = allocate_filter_image(data);
	if (!filter)
		return (NULL);
	init_blur_calc(data, filter, gradient, &calc);
	y = 0;
	while (y < filter->height)
	{
		x = 0;
		while (x < filter->width)
		{
			fill_filter_pixel(filter, (t_pixel_blur){x, y, radius},
				&calc, &data->blur_lookup);
			x++;
		}
		y++;
	}
	return (filter);
}

static void	init_blur_calc(t_data *data, t_img *filter, double gradient,
		t_blur_calc *calc)
{
	calc->center_x = filter->width / 2.0;
	calc->center_y = filter->height / 2.0;
	calc->max_distance = fast_sqrt(&data->blur_lookup, calc->center_x
			* calc->center_x + calc->center_y * calc->center_y);
	calc->inv_gradient = 1.0 / (gradient * 0.5);
}
