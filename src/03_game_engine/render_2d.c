

#include "../../includes/keycodes.h"
#include "../../includes/types.h"
#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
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
	if (data->keys.s)
		move_backward(move);
	if (data->keys.a)
		move_left(move);
	if (data->keys.d)
		move_right(move);
	draw_map_2d(render);
	draw_player(render);
	draw_direction(render);
	free(render);
	return (true);
}
