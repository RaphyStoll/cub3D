/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:42:42 by blucken           #+#    #+#             */
/*   Updated: 2025/11/26 13:45:16 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	adjust_blur(t_data *data);
static void	adjust_rotspeed(t_data *data);
static void	adjust_movespeed(t_data *data);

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
	data->death.x_osc += 1;
	if (angle < 0)
		camera_up(data, (fabs(angle)) * 4);
	if (data->death.isdead)
		rotate_img(data, (int)angle);
	if (data->death.x_osc > 180)
		data->death.state = GAME_OVER;
}

/**
 * @brief target to go -1.18 radius
 * hope u like magic numbers
 * unused ratio atm, goal is to be dynamic
 * @param data 
 */
static void	adjust_blur(t_data *data)
{
	static bool		init = false;
	static float	ratio = 0.0;

	if (!init)
	{
		ratio = fabs(data->blur_radius - 1.18);
		ratio /= 90.0;
	}
	(void)ratio;
	if (data->blur_radius > -1.5 && data->blur_radius > -0.15)
		set_blur_params(data, data->blur_radius - 0.01,
			data->blur_gradient -0.00058);
	else if (data->blur_radius > -1.5 && data->blur_radius <= -0.15)
		set_blur_params(data, data->blur_radius - 0.0022,
			data->blur_gradient -0.00058);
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
