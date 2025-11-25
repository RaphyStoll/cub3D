/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_ai.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 17:01:35 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:16:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	move_to_cell(t_data *data, t_enemy *e, int nx, int ny);
static void	move_direct(t_data *data, t_enemy *e, int tx, int ty);
static int	find_next_cell(t_path_req *r, int *nx, int *ny);

void	enemy_ai_update_one(t_data *data, t_enemy *enemy)
{
	int			nx;
	int			ny;
	t_path_req	req;

	if (!enemy || !enemy->is_active)
		return ;
	req.sx = (int)floor(enemy->pos_x);
	req.sy = (int)floor(enemy->pos_y);
	req.tx = (int)floor(data->player.pos_x);
	req.ty = (int)floor(data->player.pos_y);
	req.data = data;
	req.nx = -1;
	req.ny = -1;
	if (req.sx == req.tx && req.sy == req.ty)
		return ;
	if (find_next_cell(&req, &nx, &ny))
		move_to_cell(data, enemy, nx, ny);
	else
		move_direct(data, enemy, req.tx, req.ty);
	nx = (int)floor(enemy->pos_x);
	ny = (int)floor(enemy->pos_y);
	if (nx == req.tx && ny == req.ty)
		data->death.isdead = true;
}

static void	move_to_cell(t_data *data, t_enemy *e, int nx, int ny)
{
	t_point	target;
	t_point	delta;
	t_point	newpos;
	double	dist;
	double	step;

	target.x = nx + 0.5;
	target.y = ny + 0.5;
	delta.x = target.x - e->pos_x;
	delta.y = target.y - e->pos_y;
	dist = sqrt(delta.x * delta.x + delta.y * delta.y);
	if (dist < 1e-6)
		return ;
	step = fmin(0.05, dist);
	newpos.x = e->pos_x + (delta.x / dist) * step;
	newpos.y = e->pos_y + (delta.y / dist) * step;
	if (is_valid_position(data, newpos.x, e->pos_y))
		e->pos_x = newpos.x;
	if (is_valid_position(data, e->pos_x, newpos.y))
		e->pos_y = newpos.y;
}

static void	move_direct(t_data *data, t_enemy *e, int tx, int ty)
{
	t_point	delta;
	t_point	trypos;
	double	dist;
	double	step;

	delta.x = (tx + 0.5) - e->pos_x;
	delta.y = (ty + 0.5) - e->pos_y;
	dist = sqrt(delta.x * delta.x + delta.y * delta.y);
	if (dist <= 1e-6)
		return ;
	step = fmin(0.05, dist);
	trypos.x = e->pos_x + (delta.x / dist) * step;
	trypos.y = e->pos_y + (delta.y / dist) * step;
	if (is_valid_position(data, trypos.x, e->pos_y))
		e->pos_x = trypos.x;
	if (is_valid_position(data, e->pos_x, trypos.y))
		e->pos_y = trypos.y;
}

static int	find_next_cell(t_path_req *r, int *nx, int *ny)
{
	if (!enemy_find_next_step_struct(r))
		return (0);
	*nx = r->nx;
	*ny = r->ny;
	return (1);
}
