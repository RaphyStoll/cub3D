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

void	win_clear(t_window *win)
{
	if (win && win->mlx_ptr && win->win_ptr)
		mlx_clear_window(win->mlx_ptr, win->win_ptr);
}

void	win_set_title(t_window *win, char *title)
{
	if (!win || !title)
		return ;
	mlx_string_put(win->mlx_ptr, win->win_ptr, 10, 10, 0xFFFFFF, title);
}