#include "cub3d.h"

static void	sync_player_vectors_after_2d(t_data *data);

bool	rendering(t_data *data)
{
	static int	previous_mode = MODE_3D;
	data->render_mode = MODE_3D;
	if (data->keys.v == true)
		data->render_mode = MODE_2D;
	else
	{
		if (previous_mode == MODE_2D)
			sync_player_vectors_after_2d(data);
		data->render_mode = MODE_3D;
	}
	previous_mode = data->render_mode;
	if (data->render_mode == MODE_2D)
	{
		if (render_debug_2d(data))
			return (false);
	}
	else if (data->render_mode == MODE_3D)
	{
		if (render_3d(data))
			return (false);
	}
	else if (data->render_mode == MODE_HYBRID)
	{
		if (render_hybrid(data))
			return (false);
	}
	return (true);
}

static void	sync_player_vectors_after_2d(t_data *data)
{
	printf("Syncing player vectors after 2D mode\n");
	printf("Before sync - pos: (%.2f, %.2f), dir: (%.2f, %.2f), plane: (%.2f, %.2f)\n",
		data->player.pos_x, data->player.pos_y,
		data->player.dir_x, data->player.dir_y,
		data->player.plane_x, data->player.plane_y);
	if (data->player.dir_x == 0.0 && data->player.dir_y == 0.0)
	{
		printf("Direction vectors are zero! Reinitializing...\n");
		data->player.dir_x = 0;
		data->player.dir_y = -1;
		data->player.plane_x = 0.66;
		data->player.plane_y = 0;
	}
	printf("After sync - dir: (%.2f, %.2f), plane: (%.2f, %.2f)\n",
		data->player.dir_x, data->player.dir_y,
		data->player.plane_x, data->player.plane_y);
}
