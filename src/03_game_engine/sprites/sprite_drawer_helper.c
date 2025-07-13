/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_drawer_helper.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:12:46 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:13:18 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	process_sprite_movement(t_data *data, t_sprite *sprite)
{
	(void)data;
	(void)sprite;
	return ;
}

void	calculate_sprite_transform(t_data *data, t_sprite *sprite,
	double *transform_x, double *transform_y)
{
	double	sprite_x;
	double	sprite_y;
	double	inv_det;

	process_sprite_movement(data, sprite);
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
	int	sprite_height;
	int	sprite_width;
	int	sprite_screen_x;
	int	v_move_screen;
	int	draw_start_y;
	int	draw_end_y;

	calculate_sprite_dimensions(sprite, transform_y, &sprite_height,
		&sprite_width);
	sprite_screen_x = (int)((WIN_WIDTH / 2) * (1 + transform_x / transform_y));
	v_move_screen = (int)(sprite->z_offset / transform_y);
	draw_params[0] = sprite_height;
	draw_params[1] = sprite_width;
	draw_params[2] = -sprite_width / 2 + sprite_screen_x;
	draw_start_y = -sprite_height / 2 + WIN_HEIGHT / 2 + v_move_screen;
	if (draw_start_y < 0)
		draw_start_y = 0;
	draw_params[3] = draw_start_y;
	draw_end_y = sprite_height / 2 + WIN_HEIGHT / 2 + v_move_screen;
	if (draw_end_y >= WIN_HEIGHT)
		draw_end_y = WIN_HEIGHT - 1;
	draw_params[4] = draw_end_y;
	draw_params[5] = (int)transform_y;
	draw_params[6] = WIN_HEIGHT / 2 + v_move_screen;
}
