/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:29:33 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 16:29:37 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_player_direction_north(t_data *data);
static void	set_player_direction_south(t_data *data);
static void	set_player_direction_east(t_data *data);
static void	set_player_direction_west(t_data *data);

void	initialize_player(t_data *data, int y, int x, char direction)
{
	data->player.pos_x = x + 0.5;
	data->player.pos_y = y + 0.5;
	if (direction == 'N')
		set_player_direction_north(data);
	else if (direction == 'S')
		set_player_direction_south(data);
	else if (direction == 'E')
		set_player_direction_east(data);
	else if (direction == 'W')
		set_player_direction_west(data);
	data->map.grid[y][x] = '0';
	data->player.movespeed = MOVE_SPEED;
	data->player.rotspeed = ROT_SPEED;
}

static void	set_player_direction_north(t_data *data)
{
	data->player.dir_x = 0;
	data->player.dir_y = -1;
	data->player.plane_x = 0.66;
	data->player.plane_y = 0;
}

static void	set_player_direction_south(t_data *data)
{
	data->player.dir_x = 0;
	data->player.dir_y = 1;
	data->player.plane_x = -0.66;
	data->player.plane_y = 0;
}

static void	set_player_direction_east(t_data *data)
{
	data->player.dir_x = 1;
	data->player.dir_y = 0;
	data->player.plane_x = 0;
	data->player.plane_y = 0.66;
}

static void	set_player_direction_west(t_data *data)
{
	data->player.dir_x = -1;
	data->player.dir_y = 0;
	data->player.plane_x = 0;
	data->player.plane_y = -0.66;
}
