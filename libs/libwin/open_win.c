/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_win.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 17:44:10 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/06/28 17:55:26 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "window.h"
#include "../errorlib/exit_code.h"
#include <stdbool.h>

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

static void window_init(t_window *window)
{
	window = malloc(sizeof(t_window));
	if (!window)
		ft_exit_error("Error\nt_window malloc failed");
	window = window_setup(window);
	return (window);
}

static bool	get_monitor_size(t_game *game, char a)
{
	int	max_w;
	int	max_h;

	if (mlx_get_screen_size(game->window->mlx_ptr, &max_w, &max_h) == 0)
	{
		ft_printf("Screen size: %d x %d\n", max_w, max_h);
	}
	if (a == 'w')
		return (max_w);
	else if (a == 'h')
		return (max_h);
	return (true);
}

t_window *window_setup(t_window *win)
{
	win->mlx_ptr = mlx_init(win);
	if (win->mlx_ptr)
		exit(WIN_ERROR);
	win->win_width = TITLE_SIZE;
	win->win_height = TITLE_SIZE;
	win->win_ptr = mlx_new_window(win->mlx_ptr, win->win_width, win->win_height,
		"Cub3D");
	win->title_size = TITLE_SIZE;
	win->max_h = mlx_get



}