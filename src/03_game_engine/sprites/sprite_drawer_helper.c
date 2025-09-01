/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_drawer_helper.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:03:09 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 15:03:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	calculate_sprite_transform(t_data *data, t_sprite *sprite,
	double *transform_x, double *transform_y)
{
	double	sprite_x;
	double	sprite_y;
	double	inv_det;

	sprite_x = sprite->pos_x - data->player.pos_x;
	sprite_y = sprite->pos_y - data->player.pos_y;
	inv_det = 1.0 / (data->player.plane_x * data->player.dir_y
			- data->player.dir_x * data->player.plane_y);
	*transform_x = inv_det * (data->player.dir_y * sprite_x
			- data->player.dir_x * sprite_y);
	*transform_y = inv_det * (-data->player.plane_y * sprite_x
			+ data->player.plane_x * sprite_y);
}

void	calculate_sprite_dimensions(t_sprite *sprite, double transform_y,
	int *sprite_height, int *sprite_width)
{
	*sprite_height = abs((int)(WIN_HEIGHT / transform_y * sprite->scale));
	*sprite_width = abs((int)(WIN_HEIGHT / transform_y * sprite->scale));
}

void	setup_draw_params(t_sprite *sprite, double transform_x,
	double transform_y, int *draw_params)
{
	t_sprite_draw_p	p;

	calculate_sprite_dimensions(sprite, transform_y, &p.sprite_height,
		&p.sprite_width);
	p.sprite_screen_x = (int)((WIN_WIDTH / 2)
			* (1 + transform_x / transform_y));
	p.v_move_screen = (int)(sprite->z_offset / transform_y);
	draw_params[0] = p.sprite_height;
	draw_params[1] = p.sprite_width;
	draw_params[2] = -p.sprite_width / 2 + p.sprite_screen_x;
	p.draw_start_y = -p.sprite_height / 2 + WIN_HEIGHT / 2 + p.v_move_screen;
	if (p.draw_start_y < 0)
		p.draw_start_y = 0;
	draw_params[3] = p.draw_start_y;
	p.draw_end_y = p.sprite_height / 2 + WIN_HEIGHT / 2 + p.v_move_screen;
	if (p.draw_end_y >= WIN_HEIGHT)
		p.draw_end_y = WIN_HEIGHT - 1;
	draw_params[4] = p.draw_end_y;
	draw_params[5] = (int)transform_y;
	draw_params[6] = WIN_HEIGHT / 2 + p.v_move_screen;
}
