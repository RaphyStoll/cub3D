/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   win_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:06:47 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 21:06:47 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "window.h"
#include <stdlib.h>

void	win_destroy(t_window *win)
{
	if (win->win_ptr)
		mlx_destroy_window(win->mlx_ptr, win->win_ptr);
	if (win->mlx_ptr)
		free(win->mlx_ptr);
	free(win);
}

void	win_clear(void *mlx_ptr, void *win_ptr)
{
	if (mlx_ptr && win_ptr)
		mlx_clear_window(mlx_ptr, win_ptr);
}

void	win_set_title(t_window *win, char *title)
{
	if (!win || !title)
		return ;
	mlx_string_put(win->mlx_ptr, win->win_ptr, 10, 10, 0xFFFFFF, title);
}