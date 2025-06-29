/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_win.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 17:44:10 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/06/29 13:14:59 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../errorlib/exit_code.h"
#include "window.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WIN_HEIGHT 200
#define WIN_WIDTH 200

#if defined(__APPLE__)
# include "../../minilibx_opengl/mlx.h"

static void	mlx_get_screen_size(int *mlx_ptr, int *w, int *h)
{
	(void)mlx_ptr;
	(void)w;
	(void)h;
}
#elif defined(__linux__)
# include "../../minilibx-linux/mlx.h"
#else
# error "Unsupported platform: Only macOS and Linux are supported"
#endif

static bool	get_monitor_size(t_window *win, int *max_w, int *max_h)
{
	if (mlx_get_screen_size(win->mlx_ptr, max_w, max_h) == 0)
	{
		printf("Screen size: %d x %d\n", *max_w, *max_h);
		return (false);
	}
	return (true);
}

static t_window	*window_setup(t_window *win)
{
	win->mlx_ptr = mlx_init(win);
	if (!win->mlx_ptr)
		exit(WIN_ERROR);
	win->win_ptr = mlx_new_window(win->mlx_ptr, WIN_WIDTH, WIN_HEIGHT, "Cub3D");
	if (!win->win_ptr)
		exit(WIN_ERROR);
	win->title_size = TITLE_SIZE;
	if (get_monitor_size(win, &win->max_w, &win->max_h))
		exit(WIN_ERROR);
	return (win);
}

t_window	*window_init(void)
{
	t_window	*win;

	win = malloc(sizeof(t_window));
	if (!win)
		exit(WIN_ERROR);
	return (window_setup(win));
}

void	win_destroy(t_window *win)
{
	if (win->win_ptr)
		mlx_destroy_window(win->mlx_ptr, win->win_ptr);
	if (win->mlx_ptr)
		free(win->mlx_ptr);
	free(win);
}

void	win_clear(t_window *win)
{
	if (win && win->mlx_ptr && win->win_ptr)
		mlx_clear_window(win->mlx_ptr, win->win_ptr);
}
void	win_resize(t_window *win, int w, int h)
{
	if (!win || !win->mlx_ptr)
		return ;
	if (win->win_ptr)
		mlx_destroy_window(win->mlx_ptr, win->win_ptr);
	win->win_ptr = mlx_new_window(win->mlx_ptr, w, h, "Cub3D");
	if (!win->win_ptr)
		return ;
	return ;
}

void	window_put_image(t_window *win, void *img_ptr)
{
	if (!win || !win->mlx_ptr || !win->win_ptr || !img_ptr)
		return ;
	mlx_put_image_to_window(win->mlx_ptr, win->win_ptr, img_ptr, 0, 0);
}

void	win_set_title(t_window *win, char *title)
{
	if (!win || !title)
		return ;
	mlx_string_put(win->mlx_ptr, win->win_ptr, 10, 10, 0xFFFFFF, title);
}