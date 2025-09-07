/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_to_center.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 13:21:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 13:36:03 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#if defined(__APPLE__)

int	xplat_mouse_move(void *mlx, void *win, int x, int y)
{
	(void)mlx;
	return (mlx_mouse_move(win, x, y));
}
#elif defined(__linux__)

int	xplat_mouse_move(void *mlx, void *win, int x, int y)
{
	return (mlx_mouse_move(mlx, win, x, y));
}
#else

int	xplat_mouse_move(void *mlx, void *win, int x, int y)
{
	(void)mlx;
	(void)win;
	(void)x;
	(void)y;
	return (-1);
}
#endif

int	move_mouse_to_center(void *mlx, void *win, int w, int h)
{
	return (xplat_mouse_move(mlx, win, w / 2, h / 2));
}
