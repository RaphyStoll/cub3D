/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:42:42 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 15:34:08 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	adjust_blur(t_data *data);
static void	adjust_rotspeed(t_data *data);
static void	adjust_movespeed(t_data *data);
//static void	death_state(t_data *data);

void	death(t_data *data)
{
	float	angle;

	if (!data || !data->death.isdead)
		return ;
	angle = 0.0;
	adjust_blur(data);
	adjust_movespeed(data);
	adjust_rotspeed(data);
	if (data->death.x_osc > 72)
		angle = -90.0;
	else
	{
		angle = compute_poly3((t_poly){-1.0 / 10000.0, -1.0 / 100.0, 0.0, 0.0,
				data->death.x_osc});
		if (data->death.x_osc < 0)
			angle *= -1;
	}
	data->death.x_osc++;
	if (angle < 0)
		camera_up(data, (fabs(angle)) * 4);
	if (data->death.isdead)
		rotate_img(data, (int)angle);
	if (data->death.x_osc > 180)
		data->death.state = GAME_OVER;
	//death_state(data);
}
/*
static void	death_state(t_data *data)
{
	if (data->player_is_dead)
	{
		data->player_is_dead = true;
		data->state = DEAD;
		state_machine(data);
	}
}
*/

static void	adjust_blur(t_data *data)
{
	data->blur_radius -= 0.002;
}

static void	adjust_rotspeed(t_data *data)
{
	if (data->death.x_osc == -100)
		data->death.rot_cpy = data->player.rotspeed;
	if (data->player.rotspeed > 0)
		data->player.rotspeed -= (data->death.rot_cpy / 150.0);
	else
		data->player.rotspeed = 0.0;
}

static void	adjust_movespeed(t_data *data)
{
	if (data->death.x_osc == -100)
		data->death.speed_cpy = data->player.movespeed;
	if (data->player.movespeed > 0)
		data->player.movespeed -= (data->death.speed_cpy / 150.0);
	else
		data->player.movespeed = 0.0;
}
