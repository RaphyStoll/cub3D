/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_map_debug.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:12:52 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:14:25 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	print_map_debug(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->debug_mode || !DEBUG_MODE || !data->map.grid)
		return ;
	printf_debug("\n=== MAP DEBUG ===\n");
	y = 0;
	while (y < data->map.height && data->map.grid[y])
	{
		x = 0;
		while (x < data->map.width && data->map.grid[y][x])
		{
			printf_debug("%c", data->map.grid[y][x]);
			x++;
		}
		printf_debug("\n");
		y++;
	}
	if (data->player.pos_x != 0.0 || data->player.pos_y != 0.0)
		printf_debug("Player position: (%.2f, %.2f)\nPlayer direction: (%.2f, \
			%.2f)\n", data->player.pos_x, data->player.pos_y,
			data->player.dir_x, data->player.dir_y);
}

void	debug_map_loading(char *line, int line_num, const char *stage)
{
	char	*temp_line;

	temp_line = NULL;
	temp_line = ft_strdup(line);
	ft_cancel_newline_at_end(temp_line);
	if (!DEBUG_MODE)
		return ;
	printf_debug(" LOADING [%s] - Line %d: ", stage, line_num);
	if (temp_line)
		printf_debug("'%s'\n", temp_line);
	else
		printf_debug("NULL\n");
	free(temp_line);
}

static void	print_map_grid_lines(t_data *data)
{
	int	y;

	y = 0;
	while (y < data->map.height)
	{
		if (!data->map.grid[y])
			printf_debug("%3d: (null)\n", y + 1);
		else
			printf_debug("%3d: %s\n", y + 1, data->map.grid[y]);
		y++;
	}
}

void	print_detailed_map_info(t_data *data)
{
	if (!data || !data->debug_mode || !data->map.grid)
		return ;
	printf_debug("=== Map Info ===\n");
	printf_debug("Map dimensions: %d x %d\n", data->map.width,
		data->map.height);
	printf_debug("Map content:\n");
	if (!data->map.grid)
	{
		printf_debug("Map grid is NULL\n");
		return ;
	}
	print_map_grid_lines(data);
	printf_debug("\n");
}
