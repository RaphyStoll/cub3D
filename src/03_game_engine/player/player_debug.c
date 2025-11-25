/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_debug.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 19:15:44 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 16:17:46 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"
#include <stdio.h>

static void	print_map_around_player(t_data *data, int map_x, int map_y);
static void	print_player_info(t_data *data, int map_x, int map_y);
static void	print_map_row(t_data *data, int map_x, int y);
static char	get_map_char(t_data *data, int x, int y);

/**
 * @brief Prints the player's position and the surrounding map in debug mode.
 *
 * @param data Pointer to the game data structure.
 */
void	debug_player_position(t_data *data)
{
	int	map_x;
	int	map_y;

	if (data->debug_mode && DEBUG_POS)
	{
		map_x = (int)data->player.pos_x;
		map_y = (int)data->player.pos_y;
		print_player_info(data, map_x, map_y);
		print_map_around_player(data, map_x, map_y);
	}
}

static void	print_player_info(t_data *data, int map_x, int map_y)
{
	printf("Player pos: (%.2f, %.2f) map_cell: (%d, %d)\n",
		data->player.pos_x, data->player.pos_y, map_x, map_y);
	printf("dir: (%.2f, %.2f) plane: (%.2f, %.2f)\n",
		data->player.dir_x, data->player.dir_y,
		data->player.plane_x, data->player.plane_y);
}

static void	print_map_around_player(t_data *data, int map_x, int map_y)
{
	int	y;

	ft_printf("Map around player:\n");
	y = map_y - 1;
	while (y <= map_y + 1)
	{
		print_map_row(data, map_x, y);
		ft_printf("\n");
		y++;
	}
	ft_printf("---\n");
}

static void	print_map_row(t_data *data, int map_x, int y)
{
	int	x;

	x = map_x - 1;
	while (x <= map_x + 1)
	{
		ft_printf("%c", get_map_char(data, x, y));
		x++;
	}
}

static char	get_map_char(t_data *data, int x, int y)
{
	if (x >= 0 && x < data->map.width && y >= 0 && y < data->map.height)
		return (data->map.grid[y][x]);
	else
		return ('X');
}
