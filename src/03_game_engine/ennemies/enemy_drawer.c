/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_drawer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:38:54 by blucken           #+#    #+#             */
/*   Updated: 2025/11/22 16:05:45 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	calculate_enemy_transform(t_data *data, t_enemy *enemy,
				double *transform_x, double *transform_y);
static void	calculate_enemy_screen_params(t_enemy *enemy,
				double tx, double ty, t_sprite_params *params);
static void	calculate_enemy_draw_bounds(t_sprite_params *params);

void	draw_sprite(t_data *data, t_enemy *enemy)
{
	double			transform_x;
	double			transform_y;
	t_sprite_params	params;
	t_img			*texture;

	texture = &data->textures.enemy;
	calculate_enemy_transform(data, enemy, &transform_x, &transform_y);
	calculate_enemy_screen_params(enemy, transform_x, transform_y, &params);
	calculate_enemy_draw_bounds(&params);
	draw_sprite_pixels(data, texture, &params, transform_y);
}

static void	calculate_enemy_transform(t_data *data, t_enemy *enemy,
	double *transform_x, double *transform_y)
{
	double	sprite_x;
	double	sprite_y;
	double	inv_det;

	sprite_x = enemy->pos_x - data->player.pos_x;
	sprite_y = enemy->pos_y - data->player.pos_y;
	inv_det = 1.0 / (data->player.plane_x * data->player.dir_y
			- data->player.dir_x * data->player.plane_y);
	*transform_x = inv_det * (data->player.dir_y * sprite_x
			- data->player.dir_x * sprite_y);
	*transform_y = inv_det * (-data->player.plane_y * sprite_x
			+ data->player.plane_x * sprite_y);
}

static void	calculate_enemy_screen_params(t_enemy *enemy,
	double tx, double ty, t_sprite_params *params)
{
	double	scaled_height;
	double	scaled_width;

	params->sprite_screen_x = (int)((WIN_WIDTH / 2)
			* (1 + tx / ty));
	scaled_height = ENEMY_DEFAULT_HEIGHT * enemy->scale * ENEMY_SCALE;
	scaled_width = ENEMY_DEFAULT_WIDTH * enemy->scale * ENEMY_SCALE;
	params->sprite_height = abs((int)(WIN_HEIGHT / ty
				* scaled_height / 64));
	params->sprite_width = abs((int)(WIN_HEIGHT / ty
				* scaled_width / 64));
	params->v_move_screen = (int)(enemy->z_offset / ty);
}

static void	calculate_enemy_draw_bounds(t_sprite_params *params)
{
	params->draw_start_y = -params->sprite_height / 2 + WIN_HEIGHT / 2
		+ params->v_move_screen;
	if (params->draw_start_y < 0)
		params->draw_start_y = 0;
	params->draw_end_y = params->sprite_height / 2 + WIN_HEIGHT / 2
		+ params->v_move_screen;
	if (params->draw_end_y >= WIN_HEIGHT)
		params->draw_end_y = WIN_HEIGHT - 1;
	params->draw_start_x = -params->sprite_width / 2
		+ params->sprite_screen_x;
	if (params->draw_start_x < 0)
		params->draw_start_x = 0;
	params->draw_end_x = params->sprite_width / 2 + params->sprite_screen_x;
	if (params->draw_end_x >= WIN_WIDTH)
		params->draw_end_x = WIN_WIDTH - 1;
}
