/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 13:58:45 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 10:27:57 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	handle_mouse_move(int x, int y, void *param)
{
	t_data	*data;
	int		cx;
	int		cy;
	int		dx;
	double	angle;

	(void)y;
	data = (t_data *)param;
	if (!data || !data->win || data->state != GAME || data->death.isdead)
		return (0);
	cx = WIN_WIDTH / 2;
	cy = WIN_HEIGHT / 2;
	dx = x - cx;
	if (dx)
	{
		angle = (double)dx * MOUSE_SENSITIVITY * data->player.rotspeed;
		rotate_camera(data, angle);
		move_mouse_to_center(data->mlx, data->win, cx, cy);
	}
	return (0);
}

int	handle_mouse_button(int button, int x, int y, void *param)
{
	(void)button;
	(void)x;
	(void)y;
	(void)param;
	return (0);
}
