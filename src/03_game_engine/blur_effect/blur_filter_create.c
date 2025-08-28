/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blur_filter_create.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 14:05:52 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 14:05:52 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_blur_calc(t_img *filter, double gradient, t_blur_calc *calc)
{
	calc->center_x = filter->width / 2.0;
	calc->center_y = filter->height / 2.0;
	calc->max_distance = sqrt(calc->center_x * calc->center_x + calc->center_y * calc->center_y);
	calc->inv_gradient = 1.0 / (gradient * 0.5);
}

static void	process_filter_row(t_img *filter, int y, double radius,
				t_blur_calc *calc, t_blur_lookup *lookup)
{
	int	x;

	x = 0;
	while (x < filter->width)
	{
		fill_filter_pixel(filter, x, y, radius, calc, lookup);
		x++;
	}
}

t_img	*create_blur_filter(t_data *data, double radius, double gradient)
{
	t_img		*filter;
	t_blur_calc	calc;
	int			y;

	filter = allocate_filter_image(data);
	if (!filter)
		return (NULL);
	init_blur_calc(filter, gradient, &calc);
	y = 0;
	while (y < filter->height)
	{
		process_filter_row(filter, y, radius, &calc, &data->blur_lookup);
		y++;
	}
	return (filter);
}
