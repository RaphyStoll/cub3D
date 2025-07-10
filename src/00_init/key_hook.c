#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

void	key_hook(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop_hook(data->mlx, render_key, data);
	mlx_loop(data->mlx);
}

int	handle_key(int keycode, t_data *data)
{
	if (keycode == KEY_W || keycode == KEY_UP)
		data->keys.w = true;
	else if (keycode == KEY_A)
		data->keys.a = true;
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		data->keys.s = true;
	else if (keycode == KEY_D)
		data->keys.d = true;
	else if (keycode == KEY_TAB)
		data->keys.tab = true;
	else if (keycode == KEY_SPACE)
		data->keys.space = true;
	else if (keycode == KEY_SHIFT)
		data->keys.shift = true;
	else if (keycode == KEY_M)
		data->keys.m = true;
	else if (keycode == KEY_E)
		data->keys.e = true;
	else if (keycode == KEY_V)
		data->keys.v = true;
	else if (keycode == KEY_RIGHT)
		data->keys.right = true;
	else if (keycode == KEY_LEFT)
		data->keys.left = true;
	else if (keycode == KEY_ESC)
		exit_handler(data);
	else
		printf("key not mapped [%d]\n", keycode);
	return (0);
}

int	handle_key_release(int keycode, t_data *data)
{
	if (keycode == KEY_W || keycode == KEY_UP)
		data->keys.w = false;
	else if (keycode == KEY_A)
		data->keys.a = false;
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		data->keys.s = false;
	else if (keycode == KEY_D)
		data->keys.d = false;
	else if (keycode == KEY_TAB)
		data->keys.tab = false;
	else if (keycode == KEY_SPACE)
		data->keys.space = false;
	else if (keycode == KEY_SHIFT)
		data->keys.shift = false;
	else if (keycode == KEY_M)
		data->keys.m = false;
	else if (keycode == KEY_E)
		data->keys.e = false;
	else if (keycode == KEY_V)
		data->keys.v = false;
	else if (keycode == KEY_RIGHT)
		data->keys.right = false;
	else if (keycode == KEY_LEFT)
		data->keys.left = false;
	return (0);
}

int	render_key(t_data *data)
{
	render_debug_2d(data);
	return (0);
}

int	exit_handler(t_data *data)
{
	cleanup(data);
	exit(0);
	return (0);
}