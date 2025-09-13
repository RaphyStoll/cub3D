/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mouse.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 11:02:59 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 11:03:02 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#if defined(__APPLE__)

int	xplate_mouse_init(void *mlx, void *win)
{
	(void)mlx;
	(void)win;
	return (mlx_mouse_init());
}
#elif defined(__linux__)

int	xplate_mouse_init(void *mlx, void *win)
{
	return (mlx_mouse_init(mlx, win));
}

#else

int	xplate_mouse_init(void *mlx, void *win)
{
	(void)mlx;
	(void)win;
	return (-1);
}
#endif

int	mouse_init(void *mlx, void *win)
{
	return (xplate_mouse_init(mlx, win));
}
