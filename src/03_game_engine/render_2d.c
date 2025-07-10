/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_2d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 00:15:44 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/10 00:15:47 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/keycodes.h"
#include "../../includes/types.h"
#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "../../includes/types.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

bool	render_debug_2d(t_data *data)
{
	t_render2d	*render;
	t_movectx	*move;

	render = init_render();
	if (!render)
		return (false);
	render->mlx = data->mlx;
	render->win = data->win;
	render->player = &data->player;
	render->grid = data->map.grid;
	move = init_movectx();
	move->player = &data->player;
	move->grid = data->map.grid;
	move->speed = PLAYER_SPEED;
	if (data->keys.w)
		move_forward(move);
	if (data->keys.s)
		move_backward(move);
	if (data->keys.a)
		move_left(move);
	if (data->keys.d)
		move_right(move);
	if (data->keys.right)
		rotate_player(move, data->player.rotspeed);
	if (data->keys.left)
		rotate_player(move, -data->player.rotspeed);
	draw_map_2d(render);
	draw_player(render);
	draw_direction(render);
	free(render);
	free(move);
	return (true);
}
