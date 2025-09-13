/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_hide.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 13:21:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 10:48:16 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#if defined(__APPLE__)

int	xplate_mouse_hide(void *mlx, void *win)
{
	(void)mlx;
	(void)win;
	return (mlx_mouse_hide());
}
#elif defined(__linux__)

int	xplate_mouse_hide(void *mlx, void *win)
{
	return (mlx_mouse_hide(mlx, win));
}

#else

int	xplate_mouse_hide(void *mlx, void *win)
{
	(void)mlx;
	(void)win;
	return (-1);
}
#endif

int	mouse_hide(void *mlx, void *win)
{
	return (xplate_mouse_hide(mlx, win));
}
