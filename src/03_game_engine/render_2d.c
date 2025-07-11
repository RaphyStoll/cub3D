/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_2d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 00:15:44 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/10 19:56:36 by raphaelferr      ###   ########.fr       */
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

static t_render2d	*setup_render_context(t_data *data);
static t_movectx	*setup_movement_context(t_data *data);
static void			handle_2d_movement(t_data *data, t_movectx *move);
static void			cleanup_2d_contexts(t_render2d *render, t_movectx *move);

bool	render_debug_2d(t_data *data)
{
	t_render2d	*render;
	t_movectx	*move;

	render = setup_render_context(data);
	if (!render)
		return (false);
	move = setup_movement_context(data);
	if (!move)
	{
		free(render);
		return (false);
	}
	handle_2d_movement(data, move);
	draw_map_2d(render);
	draw_player(render);
	draw_direction(render);
	cleanup_2d_contexts(render, move);
	return (true);
}

static t_render2d	*setup_render_context(t_data *data)
{
	t_render2d	*render;

	render = init_render();
	if (!render)
		return (NULL);
	render->mlx = data->mlx;
	render->win = data->win;
	render->player = &data->player;
	render->grid = data->map.grid;
	return (render);
}

static t_movectx	*setup_movement_context(t_data *data)
{
	t_movectx	*move;

	move = init_movectx();
	if (!move)
		return (NULL);
	move->player = &data->player;
	move->grid = data->map.grid;
	move->speed = PLAYER_SPEED;
	return (move);
}

static void	handle_2d_movement(t_data *data, t_movectx *move)
{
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
}

static void	cleanup_2d_contexts(t_render2d *render, t_movectx *move)
{
	free(render);
	free(move);
}
