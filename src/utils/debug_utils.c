/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:21:30 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:32:24 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	debug_print_file(const char *filename)
{
	int		fd;
	char	*line;
	int		line_num;

	if (!DEBUG_MODE)
		return ;
	printf_debug("=== Debug: File content '%s' ===\n", filename);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_printf("Unable to open file for debugging\n");
		return ;
	}
	line_num = 1;
	line = get_next_line(fd);
	while (line)
	{
		printf_debug("%3d: %s", line_num++, line);
		free(line);
		line = get_next_line(fd);
	}
	printf_debug("=== End of file ===\n\n");
	close(fd);
}

void	debug_color_values(int color, const char *label)
{
	int	r;
	int	g;
	int	b;

	if (!DEBUG_MODE)
		return ;
	r = (color >> 16) & 0xFF;
	g = (color >> 8) & 0xFF;
	b = color & 0xFF;
	printf_debug("Color %s: 0x%X (R:%d G:%d B:%d)\n", label, color, r, g, b);
}

static void	print_player_position(t_data *data)
{
	printf_debug("Player position: (%.2f, %.2f)\n",
		data->player.pos_x, data->player.pos_y);
	printf_debug("Player direction: (%.2f, %.2f)\n",
		data->player.dir_x, data->player.dir_y);
	printf_debug("Current map cell: (%d, %d)\n",
		(int)data->player.pos_x, (int)data->player.pos_y);
}

static void	print_surrounding_cells(t_data *data)
{
	int	x;
	int	y;

	printf_debug("Surrounding cells:\n");
	y = (int)data->player.pos_y - 1;
	while (y <= (int)data->player.pos_y + 1)
	{
		if (y >= 0 && y < data->map.height)
		{
			x = (int)data->player.pos_x - 1;
			while (x <= (int)data->player.pos_x + 1)
			{
				if (x >= 0 && x < (int)ft_strlen(data->map.grid[y]))
					printf_debug("  Cell [%d,%d]: %c\n", x, y,
						data->map.grid[y][x]);
				x++;
			}
		}
		y++;
	}
}

void	print_debug_info(t_data *data)
{
	if (!data || !data->debug_mode)
		return ;
	printf_debug("=== Debug Info ===\n");
	print_player_position(data);
	print_surrounding_cells(data);
	printf_debug("=================\n");
}
