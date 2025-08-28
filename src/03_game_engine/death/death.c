/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 16:35:35 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 16:35:39 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

typedef struct s_poly
{
	float	a;
	float	b;
	float	c;
	float	d;
	int		x;
}	t_poly;

static float compute_poly3(t_poly p)
{
	return (p.a * (p.x * p.x * p.x) + p.b * (p.x * p.x) + p.c * p.x + p.d);
}
static void	adjust_blur(t_data *data)
{
	//if (data->blur_gradient > 0)
	//data->blur_gradient -= 0.001;
	//if (data->blur_radius >= 0.04)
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
void	death(t_data *data)
{
	float	angle = 0.0;

	if (!data || !data->death.isdead)
		return ;
	//printf("DEATH\n");
	adjust_blur(data);
	adjust_movespeed(data);
	adjust_rotspeed(data);
	if (data->death.x_osc > 72)
		angle = -90.0;
	else
	{
		angle = compute_poly3((t_poly){-1.0/10000.0, -1.0/100.0, 0.0, 0.0, data->death.x_osc});
		if (data->death.x_osc < 0)
			angle *= -1;
	}
	data->death.x_osc++;
	if (angle < 0)
	{
		camera_up(data, (fabs(angle)) * 4);
		//printf("CAMERA_DOWN, %f\n", angle);
	}
	//printf("x = %d || current angle : %f\n", data->death.x_osc, angle);
	if (data->death.isdead)
		rotate_img(data, (int)angle);
}