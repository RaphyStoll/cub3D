#include "types.h"
#include "cub3d.h"
#include <stdbool.h>

static bool	apply_strafe_movement(t_data *data, double new_x, double new_y);
static void	calculate_left_strafe(t_data *data, double *new_x, double *new_y);
static void	calculate_right_strafe(t_data *data, double *new_x, double *new_y);

bool	player_strafe_left(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_left_strafe(data, &new_x, &new_y);
	return (apply_strafe_movement(data, new_x, new_y));
}

bool	player_strafe_right(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_right_strafe(data, &new_x, &new_y);
	return (apply_strafe_movement(data, new_x, new_y));
}

static void	calculate_left_strafe(t_data *data, double *new_x, double *new_y)
{
	*new_x = data->player.pos_x + data->player.dir_y * data->player.movespeed;
	*new_y = data->player.pos_y - data->player.dir_x * data->player.movespeed;
}

static void	calculate_right_strafe(t_data *data, double *new_x, double *new_y)
{
	*new_x = data->player.pos_x - data->player.dir_y * data->player.movespeed;
	*new_y = data->player.pos_y + data->player.dir_x * data->player.movespeed;
}

static bool	apply_strafe_movement(t_data *data, double new_x, double new_y)
{
	bool	moved;

	moved = false;
	if (is_valid_position(data, new_x, data->player.pos_y))
	{
		data->player.pos_x = new_x;
		moved = true;
	}
	if (is_valid_position(data, data->player.pos_x, new_y))
	{
		data->player.pos_y = new_y;
		moved = true;
	}
	return (moved);
}
