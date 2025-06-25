/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_parser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:49:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:49:00 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	initialize_player(t_data *data, int y, int x, char direction)
{
	data->player.pos_x = x + 0.5;
	data->player.pos_y = y + 0.5;
	if (direction == 'N')
	{
		data->player.dir_x = 0;
		data->player.dir_y = -1;
		data->player.plane_x = 0.66;
		data->player.plane_y = 0;
	}
	else if (direction == 'S')
	{
		data->player.dir_x = 0;
		data->player.dir_y = 1;
		data->player.plane_x = -0.66;
		data->player.plane_y = 0;
	}
	else if (direction == 'E')
	{
		data->player.dir_x = 1;
		data->player.dir_y = 0;
		data->player.plane_x = 0;
		data->player.plane_y = 0.66;
	}
	else if (direction == 'W')
	{
		data->player.dir_x = -1;
		data->player.dir_y = 0;
		data->player.plane_x = 0;
		data->player.plane_y = -0.66;
	}
	data->map.grid[y][x] = '0';
	data->player.movespeed = MOVE_SPEED;
	data->player.rotspeed = ROT_SPEED;
}

int	parse_map_grid(t_data *data, int fd, char *file_path)
{
	int		i;
	int		j;
	char	*line;
	int		player_found;

	(void)file_path;
	lseek(fd, 0, SEEK_SET);
	player_found = 0;
	data->map.width = 0;
	data->map.height = 0;

	while ((line = get_next_line(fd)) != NULL)
	{

		if (line[0] == '\n' || line[0] == '\0' || \
			ft_strchr("NOSWEAFCXGHIJKLM23456789", line[0]))
		{
			free(line);
			continue ;
		}

		if (line[0] == '1' || line[0] == '0' || line[0] == ' ')
		{
			free(line);
			break ;
		}
		free(line);
	}
	lseek(fd, 0, SEEK_SET);
	i = 0;
	int map_started = 0;
	data->map.height = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		debug_map_loading(line, i + 1, "count");
		if (!map_started)
		{
			if (line[0] == '1' || \
				(line[0] == '0' && (line[1] == '0' || line[1] == '1')))
				map_started = 1;
			else
			{
				free(line);
				i++;
				continue ;
			}
		}
		if (map_started)
		{
			j = 0;
			while (line[j] && line[j] != '\n')
				j++;
			if (j > data->map.width)
				data->map.width = j;
			data->map.height++;
		}
		free(line);
		i++;
	}
	if (data->debug_mode)
		printf_debug("Map dimensions detected: %d x %d\n", data->map.width, data->map.height);

	if (data->map.height == 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_DATA);
		return (-1);
	}
	data->map.grid = safe_malloc_array(data->map.height + 1, sizeof(char *), data);
	if (!data->map.grid)
		return (-1);
	lseek(fd, 0, SEEK_SET);
	map_started = 0;
	i = 0;
	while ((line = get_next_line(fd)) != NULL && i < data->map.height)
	{
		if (!map_started)
		{
			if (line[0] == '1' || \
				(line[0] == '0' && (line[1] == '0' || line[1] == '1')))
			{
				map_started = 1;
			}
			else
			{
				free(line);
				continue ;
			}
		}
		if (map_started)
		{
			debug_map_loading(line, i + 1, "loading");
			data->map.grid[i] = safe_malloc(data->map.width + 1, data);
			if (!data->map.grid[i])
			{
				free(line);
				return (-1);
			}
			j = 0;
			while (line[j] && line[j] != '\n')
			{
				if (line[j] == 'N' || line[j] == 'S' || line[j] == 'E' || line[j] == 'W')
				{
					initialize_player(data, i, j, line[j]);
					player_found = 1;
				}
				else if (line[j] >= '2' && line[j] <= '9')
				{
					if (data->sprite_count < data->max_sprites)
					{
						data->sprites[data->sprite_count].x = j + 0.5;
						data->sprites[data->sprite_count].y = i + 0.5;
						data->sprites[data->sprite_count].texture_id = line[j] - '0';
						data->sprite_count++;
						printf_debug("Added sprite %c at position (%d, %d)\n", line[j], j, i);
					}
					data->map.grid[i][j] = '0';
				}
				else
					data->map.grid[i][j] = line[j];
				j++;
			}
			while (j < data->map.width)
				data->map.grid[i][j++] = ' ';
			data->map.grid[i][j] = '\0';
			i++;
		}
		free(line);
	}
	data->map.grid[i] = NULL;
	if (data->debug_mode)
		print_detailed_map_info(data);
	return (player_found ? 0 : -1);
}

int	count_map_lines(int fd, char *line)
{
	int	count;

	count = 0;
	while (line)
	{
		free(line);
		line = get_next_line(fd);
		count++;
	}
	return (count);
}
