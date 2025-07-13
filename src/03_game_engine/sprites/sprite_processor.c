/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_processor.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:16:15 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:16:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	process_sprite_cell(t_data *data, int x, int y, int *sprite_count)
{
	if (add_sprite(data, x + 0.5, y + 0.5, data->map.grid[y][x]) == 0)
		(*sprite_count)++;
	data->map.grid[y][x] = '0';
}

static void	process_enemy_cell(t_data *data, int x, int y, int *enemy_count)
{
	if (data->map.enemy_texture)
	{
		add_enemy(data, x, y);
		(*enemy_count)++;
		data->map.grid[y][x] = '0';
	}
}

static void	process_map_row(t_data *data, int y, int *sprite_count,
	int *enemy_count)
{
	int		x;
	char	cell;
	size_t	row_len;

	x = 0;
	if (!data->map.grid[y])
		return ;
	row_len = ft_strlen(data->map.grid[y]);
	while (x < (int)row_len)
	{
		cell = data->map.grid[y][x];
		if (cell >= '2' && cell <= '9')
			process_sprite_cell(data, x, y, sprite_count);
		else if (cell == 'X')
			process_enemy_cell(data, x, y, enemy_count);
		x++;
	}
}

int	process_map_for_sprites(t_data *data)
{
	int	y;
	int	sprite_count;
	int	enemy_count;

	printf_debug("\n=== Processing map for sprites ===\n");
	sprite_count = 0;
	enemy_count = 0;
	if (!data || !data->map.grid)
	{
		printf_debug("Warning: Cannot process sprites - map grid is NULL\n");
		return (1);
	}
	y = 0;
	while (y < data->map.height && data->map.grid[y])
	{
		process_map_row(data, y, &sprite_count, &enemy_count);
		y++;
	}
	printf_debug("Found %d decorative sprites and %d enemies\n",
		sprite_count, enemy_count);
	printf_debug("=== Sprite processing complete ===\n\n");
	return (0);
}
