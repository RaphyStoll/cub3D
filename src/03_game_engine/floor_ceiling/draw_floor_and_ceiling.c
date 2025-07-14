/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_and_ceiling.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:33:15 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 20:33:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_floor_and_ceiling(t_data *data)
{
	if (data->map.has_ceiling_texture)
		draw_ceiling_texture(data);
	else
		draw_ceiling_color(data);
	if (data->map.has_floor_texture)
		draw_floor_texture(data);
	else
		draw_floor_color(data);
}
