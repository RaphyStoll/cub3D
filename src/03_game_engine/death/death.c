/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:10:39 by blucken           #+#    #+#             */
/*   Updated: 2025/08/27 17:11:23 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
static float compute_poly3(float a, float b, float c, float d, int x)
{
	return (a * (x * x * x) + b * (x * x) + c * x + d);
}
static void	adjust_blur(t_data *data)
{
	if (data->blur_gradient > 0)
		data->blur_gradient -= 0.002;
	//if (data->blur_radius >= 0.04)
	data->blur_radius -= 0.001;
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
	if (data->death.x_osc > 72)
		angle = -90.0;
	else
	{
		angle = compute_poly3(-1.0/10000.0, -1.0/100.0, 0.0, 0.0, data->death.x_osc);
		if (data->death.x_osc < 0)
			angle *= -1;
	}
	data->death.x_osc++;
	//printf("x = %d || current angle : %f\n", data->death.x_osc, angle);
	if (data->death.isdead)
		rotate_img(data, (int)angle);
}