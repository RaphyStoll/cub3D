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