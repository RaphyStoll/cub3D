/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_rotated_cell.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:33:56 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 17:34:39 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_rotated_cell(t_data *data, t_draw_rot_cell d)
{
	t_cell_params		params;
	t_rotated_cell_ctx	ctx;

	ctx.cell_size = MINIMAP_SCALE;
	ctx.enlarged_cell_size = ctx.cell_size * MINIMAP_TILE_MULTIPLIER;
	ctx.center_x = MINIMAP_SIZE / 2;
	ctx.center_y = MINIMAP_SIZE / 2;
	params.radius = MINIMAP_SIZE / 2.0;
	ctx.angle = atan2(-data->player.dir_x, data->player.dir_y);
	rotate_point((t_rot_pt){(-(d.map_x - floor(data->player.pos_x))),
		-(d.map_y - floor(data->player.pos_y)), ctx.angle, &ctx.rx, &ctx.ry});
	ctx.screen_center_x = ctx.center_x + (ctx.rx * ctx.cell_size);
	ctx.screen_center_y = ctx.center_y + (ctx.ry * ctx.cell_size);
	ctx.bbox = calculate_rotated_corners(ctx.rotated_corners, (t_rot_corner)
		{ctx.screen_center_x, ctx.screen_center_y, ctx.angle,
			ctx.enlarged_cell_size / 2.0});
	params.cell_dist = sqrt(pow(d.map_x - data->player.pos_x, 2)
			+ pow(d.map_y - data->player.pos_y, 2));
	params.view_radius = d.view_radius;
	params.color = d.color;
	fill_rotated_cell(data, ctx.bbox, ctx.rotated_corners, params);
}
