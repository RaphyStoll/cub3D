#include "types.h"
#include "cub3d.h"
#include <stdbool.h>

static bool	apply_movement(t_data *data, double new_x, double new_y);
static void	calculate_forward_movement(t_data *data, double *new_x, double *new_y);
static void	calculate_backward_movement(t_data *data, double *new_x, double *new_y);

bool	player_move_forward(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_forward_movement(data, &new_x, &new_y);
	return (apply_movement(data, new_x, new_y));
}

bool	player_move_backward(t_data *data)
{
	double	new_x;
	double	new_y;

	calculate_backward_movement(data, &new_x, &new_y);
	return (apply_movement(data, new_x, new_y));
}

static void	calculate_forward_movement(t_data *data, double *new_x, double *new_y)
{
	*new_x = data->player.pos_x + data->player.dir_x * data->player.movespeed;
	*new_y = data->player.pos_y + data->player.dir_y * data->player.movespeed;
}

static void	calculate_backward_movement(t_data *data, double *new_x, double *new_y)
{
	*new_x = data->player.pos_x - data->player.dir_x * data->player.movespeed;
	*new_y = data->player.pos_y - data->player.dir_y * data->player.movespeed;
}

static bool	apply_movement(t_data *data, double new_x, double new_y)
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
