/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   goal.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	show_sprites(t_data *data, char type, int shown);
static int	count_sprites(t_data *data, char type);
static int	reach_sprite(t_data *data, char type);

/* A map has a goal when it holds both things to collect and a way out. */
void	init_goal(t_data *data)
{
	ft_memset(&data->goal, 0, sizeof(t_goal));
	data->goal.total = count_sprites(data, GOAL_ITEM);
	data->goal.active = (data->goal.total > 0
			&& count_sprites(data, GOAL_EXIT) > 0);
	data->goal.message_left = GOAL_MESSAGE_MS;
	if (data->goal.active)
		show_sprites(data, GOAL_EXIT, 0);
}

/* Long gaps, as when the page is hidden, do not count in the time. */
void	update_goal(t_data *data)
{
	const unsigned long	now = get_time_in_ms();
	t_goal *const		goal = &data->goal;
	int					step;

	if (!goal->active || data->death.isdead)
		return ;
	step = 0;
	if (goal->last_tick)
		step = fmin(now - goal->last_tick, 250);
	goal->last_tick = now;
	goal->elapsed += step;
	goal->message_left -= step;
	if (goal->found < goal->total && reach_sprite(data, GOAL_ITEM))
	{
		goal->found++;
		goal->message_left = GOAL_MESSAGE_MS;
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.menu_select_game,
			.volume = VOLUME_PICKUP});
		if (goal->found == goal->total)
			show_sprites(data, GOAL_EXIT, 1);
	}
	else if (goal->found == goal->total && reach_sprite(data, GOAL_EXIT))
		data->state = WON;
}

static int	reach_sprite(t_data *data, char type)
{
	t_sprite	*sprite;
	int			i;

	i = -1;
	while (++i < data->sprite_count)
	{
		sprite = &data->sprites[i];
		if (sprite->type == type && sprite->is_active
			&& fabs(sprite->pos_x - data->player.pos_x) < GOAL_REACH
			&& fabs(sprite->pos_y - data->player.pos_y) < GOAL_REACH)
			return (sprite->is_active = 0, 1);
	}
	return (0);
}

static int	count_sprites(t_data *data, char type)
{
	int	count;
	int	i;

	count = 0;
	i = -1;
	while (++i < data->sprite_count)
		count += (data->sprites[i].type == type);
	return (count);
}

static void	show_sprites(t_data *data, char type, int shown)
{
	int	i;

	i = -1;
	while (++i < data->sprite_count)
	{
		if (data->sprites[i].type == type)
			data->sprites[i].is_active = shown;
	}
}
