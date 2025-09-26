/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_ai.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 17:01:35 by blucken           #+#    #+#             */
/*   Updated: 2025/09/26 07:33:19 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
		data->death.isdead = 1;
}

static void enemy_update_sound(t_data *data, int index)
{
	(void)index;
	t_sound_one_shot_args l;
	l.buffer_id = data->sounds.m_footsteps;
	l.is_3d = false;
	l.out_src = NULL;
	data->enemies[index].distance = sqrt(pow(data->player.pos_x + data->enemies[index].pos_x, 2) + pow(data->player.pos_y + data->enemies[index].pos_y, 2));
	data->enemies[index].distance -= 4;
	data->enemies[index].volume = VOLUME_MOB_FOOTSTEPS * 1.0/(float)data->enemies[index].distance;
	printf("e_distance = %f\n", data->enemies[index].distance);

	if(data->enemies[index].volume > 1.0)
		data->enemies[index].volume = 1.0;
	printf("%f\n",data->enemies[index].volume);
	unsigned long delta = data->last_frame_time - data->enemies[index].last_time;
	printf("data->last_frame_time = %ld\n", data->last_frame_time);
	printf("data->enemies[index].last_time = %ld\n", data->enemies[index].last_time);
	printf("delta = %ld\n", delta);
	int randed = rand() % 500;
	if (data->enemies[index].distance <= 4)
	{
		printf("rand = %d\n", randed);
		if (randed == 42)
		{
			sound_play_one_shot(data, (t_sound_one_shot_args){
				.buffer_id = data->sounds.m_voices,
				.volume = VOLUME_MOB_CRY,
				.is_3d = false,
				.out_src = NULL});
		}

	}
	if(delta > 6000)
	{
		l.volume = data->enemies[index].volume;
		sound_play_one_shot(data, l);
		data->enemies[index].last_time = data->last_frame_time;
		data->enemies[index].prev_value = 1;
	}
	// printf("playeded %d\n", data->sounds.src_enemy[index]);
	// printf("bla %d\n", data->enemies[index].prev_value);
	// if (data->sounds.src_enemy[index] > data->enemies[index].prev_value)
	// {
	// 	printf("played %d\n", data->sounds.src_enemy[index]);
	// 	sound_play_one_shot(data, (t_sound_one_shot_args){
	// 		.buffer_id = data->sounds.m_footsteps,
	// 		.volume = VOLUME_MOB_FOOTSTEPS,
	// 		.is_3d = false,
	// 		.out_src = &data->sounds.src_enemy[index]});
	// 	data->enemies[index].prev_value = data->sounds.src_enemy[index];
	// }
}

void	enemy_ai_update_all(t_data *data)
{
	int		i;

	i = 0;
	while (i < data->enemy_count)
	{
		enemy_ai_update_one(data, &data->enemies[i]);
		enemy_update_sound(data, i);
		i++;
	}
}
