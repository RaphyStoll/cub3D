/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 15:10:36 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 15:01:15 by blucken          ###   ########.fr       */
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
					printf_debug("  Cell [%d,%d]: %c\n", x, y, data->map.grid[y][x]);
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

static void	check_memory_mac(t_data *data)
{
	if (data->debug_mode)
		system("ps -o rss= -p $PPID | \
			awk '{print \"Memory usage: \"$1\" KB\"}'");
}

static void	check_memory_linux(t_data *data)
{
	FILE			*stat;
	unsigned long	vm_size;

	if (!data->debug_mode)
		return ;
	stat = fopen("/proc/self/stat", "r");
	if (stat)
	{
		(void)fscanf(stat, "%*d %*s %*c %*d %*d %*d %*d %*d %*u %*u \
			%*u %*u %*u %*u %*u %*d %*d %*d %*d %*d %*d %*u %lu", &vm_size);
		fclose(stat);
		ft_printf("Memory usage: %lu KB\n", vm_size / 1024);
		data->debug.memory = vm_size / 1000;
	}
	else
		ft_printf("Error: stat not found\n");
}

void	check_memory_usage(t_data *data)
{
	static int	count;

	if (!data->debug_mode || ++count % 100)
		return ;
	if (OS_MAC)
		check_memory_mac(data);
	else if (OS_LINUX)
		check_memory_linux(data);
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

int		check_color_validity(t_data *data)
{
	if (!data)
		return (0);
	if (data->debug_mode)
	{
		printf_debug("Floor color: %d\n", data->floor_color);
		printf_debug("Ceiling color: %d\n", data->ceiling_color);
	}
	if (data->floor_color == -1 || data->ceiling_color == -1)
		return (0);
	return (1);
}

void	print_map_debug(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->debug_mode)
		return ;
	printf_debug("\n=== MAP DEBUG ===\n");
	if (!data->map.grid)
	{
		printf_debug("Map grid is NULL\n");
		return ;
	}
	y = 0;
	while (y < data->map.height && data->map.grid[y])
	{
		x = 0;
		if (data->map.grid[y])
		{
			while (x < data->map.width && data->map.grid[y][x])
			{
				printf_debug("%c", data->map.grid[y][x]);
				x++;
			}
		}
		else
			printf_debug("(null)");
		printf_debug("\n");
		y++;
	}
	if (data->player.pos_x != 0.0 || data->player.pos_y != 0.0)
	{
		printf_debug("Player position: (%.2f, %.2f)\n",
			data->player.pos_x, data->player.pos_y);
		printf_debug("Player direction: (%.2f, %.2f)\n",
			data->player.dir_x, data->player.dir_y);
	}
	else
	{
		printf_debug("Warning: Player position not initialized\n");
	}
	printf_debug("================\n\n");
}
