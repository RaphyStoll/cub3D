

#include "../../libs/render2d/render_2d.h"
#include "../../libs/player_move/player_move.h"
#include "../../includes/types.h"
#include "../../includes/keycodes.h"
#include <stdbool.h>
#include <stdio.h>

#ifndef PLAYER_SPEED
#define PLAYER_SPEED 0.05
#endif

#ifndef ROT_SPEED
#define ROT_SPEED 0.05
#endif

bool	render_debug_2d(t_data *data)
{
	t_render2d	*render;
	t_movectx	move;

	render = init_render();
	if (!render)
		return (false);
	render->mlx = data->mlx;
	render->win = data->win;
	render->player = &data->player;
	render->grid = data->map.grid;

	move.player = &data->player;
	move.grid = data->map.grid;
	move.speed = PLAYER_SPEED;

	if (data->keys.w)
		move_forward(&move);
	if (data->keys.s)
		move_backward(&move);
	if (data->keys.a)
		move_left(&move);
	if (data->keys.d)
		move_right(&move);
	if (data->keys.left)
		rotate_player(&move, -ROT_SPEED);
	if (data->keys.right)
		rotate_player(&move, ROT_SPEED);

	draw_map_2d(render);
	draw_player(render);
	draw_direction(render);
	return (true);
}