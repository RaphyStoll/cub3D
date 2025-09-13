/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_ceiling.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:50:10 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 11:08:03 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_ceiling_floor(t_data *data)
{
	int	x;

	x = 0;
	draw_floor_and_ceiling(data);
	while (x < data->img.width)
	{
		render_column(data, data->ray, x);
		x++;
	}
}
