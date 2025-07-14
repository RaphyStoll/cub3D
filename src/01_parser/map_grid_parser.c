/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_parser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 20:23:38 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:35:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

static int	is_config_line(char *line)
{
	char	*trimmed;

	trimmed = line;
	while (*trimmed == ' ' || *trimmed == '\t')
		trimmed++;
	if (ft_strncmp(trimmed, "NO ", 3) == 0
		|| ft_strncmp(trimmed, "SO ", 3) == 0
		|| ft_strncmp(trimmed, "WE ", 3) == 0
		|| ft_strncmp(trimmed, "EA ", 3) == 0
		|| ft_strncmp(trimmed, "F ", 2) == 0
		|| ft_strncmp(trimmed, "C ", 2) == 0
		|| ft_strncmp(trimmed, "D ", 2) == 0
		|| (trimmed[0] >= '2' && trimmed[0] <= '9' && trimmed[1] == ' '))
		return (1);
	return (0);
}

static int	has_map_characters(char *line)
{
	int	k;

	k = 0;
	while (line[k] && line[k] != '\n')
	{
		if (line[k] == '1' || line[k] == '0' || line[k] == 'N'
			|| line[k] == 'S' || line[k] == 'E' || line[k] == 'W'
			|| line[k] == 'D' || (line[k] >= '2' && line[k] <= '9'))
			return (1);
		else if (line[k] != ' ' && line[k] != '\t')
			break ;
		k++;
	}
	return (0);
}

static int	should_skip_line_config(char *line, int *map_started)
{
	if (*map_started)
		return (0);
	if (is_config_line(line))
		return (1);
	if (has_map_characters(line))
	{
		*map_started = 1;
		return (0);
	}
	return (1);
}

static int	calculate_map_dimensions(t_data *data, char *file_path)
{
	int		fd;
	char	*line;
	int		map_started;
	int		j;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (-1);
	map_started = 0;
	data->map.width = 0;
	data->map.height = 0;
	while ((set(&line, get_next_line(fd))))
	{
		if (should_skip_line_config(line, &map_started))
		{
			safe_free((void **)&line);
			continue ;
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
		safe_free((void **)&line);
	}
	close(fd);
	if (data->map.height <= 0)
		return (-1);
	return (0);
}

int	count_map_lines(int fd, char *line)
{
	int	count;

	count = 0;
	while (line)
	{
		safe_free((void **)&line);
		line = get_next_line(fd);
		count++;
	}
	return (count);
}

static int	check_line_content(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != ' ' && line[i] != '\t')
			return (1);
		i++;
	}
	return (0);
}

int	validate_no_content_after_map(int fd)
{
	char	*line;
	int		line_num;

	line_num = 0;
	while ((set(&line, get_next_line(fd))))
	{
		line_num++;
		if (line[0] == '\n' || line[0] == '\0')
		{
			safe_free((void **)&line);
			continue ;
		}
		if (check_line_content(line))
		{
			ft_dprintf(STDERR_FILENO, ERROR_INVALID_CONTENT, line_num, line);
			safe_free((void **)&line);
			return (1);
		}
		safe_free((void **)&line);
	}
	return (0);
}

static int	process_player_char(t_data *data, char c, int i, int j, int *player_found)
{
	if (*player_found)
		return (ft_dprintf(STDERR_FILENO, ERROR_MULTIPLE_PLAYER), -1);
	initialize_player(data, i, j, c);
	*player_found = 1;
	return (0);
}

static void	process_sprite_char(t_data *data, char c, int i, int j)
{
	if (!data->sprites)
	{
		data->sprites = (t_sprite *)safe_malloc(sizeof(t_sprite) * data->max_sprites, data);
		if (!data->sprites)
			return;
		ft_memset(data->sprites, 0, sizeof(t_sprite) * data->max_sprites);
	}
	
	if (data->sprite_count < data->max_sprites)
	{
		data->sprites[data->sprite_count].pos_x = j + 0.5;
		data->sprites[data->sprite_count].pos_y = i + 0.5;
		data->sprites[data->sprite_count].type = c;
		data->sprites[data->sprite_count].is_active = 1;
		data->sprites[data->sprite_count].scale = 1.0;
		data->sprites[data->sprite_count].z_offset = 0;
		data->sprite_count++;
		printf_debug("Added sprite %c at position (%d, %d)\n", c, j, i);
	}
	data->map.grid[i][j] = '0';
}

static int	process_map_character(t_data *data, char *line, int i, int *player_found)
{
	int	j;

	j = 0;
	while (line[j] && line[j] != '\n')
	{
		if (line[j] == 'N' || line[j] == 'S'
			|| line[j] == 'E' || line[j] == 'W')
		{
			if (process_player_char(data, line[j], i, j, player_found) == -1)
				return (-1);
		}
		else if (line[j] >= '2' && line[j] <= '9')
			process_sprite_char(data, line[j], i, j);
		else
			data->map.grid[i][j] = line[j];
		j++;
	}
	while (j < data->map.width)
		data->map.grid[i][j++] = ' ';
	data->map.grid[i][j] = '\0';
	return (0);
}

static int	allocate_map_grid(t_data *data)
{
	if (data->map.height == 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_DATA);
		return (-1);
	}
	data->map.grid = safe_malloc_array(data->map.height + 1,
			sizeof(char *), data);
	if (!data->map.grid)
		return (-1);
	if (data->debug_mode)
		printf_debug("Map dimensions detected: %d x %d\n",
			data->map.width, data->map.height);
	return (0);
}

static int	load_map_content(t_data *data, char *file_path, int *player_found)
{
	int		fd;
	char	*line;
	int		map_started;
	int		i;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (-1);
	map_started = 0;
	i = 0;
	while ((set(&line, get_next_line(fd))) && i < data->map.height)
	{
		if (should_skip_line_config(line, &map_started))
		{
			safe_free((void **)&line);
			continue ;
		}
		if (map_started)
		{
			debug_map_loading(line, i + 1, "loading");
			data->map.grid[i] = safe_malloc(data->map.width + 1, data);
			if (!data->map.grid[i]
				|| process_map_character(data, line, i, player_found) == -1)
			{
				safe_free((void **)&line);
				close(fd);
				return (-1);
			}
			i++;
		}
		safe_free((void **)&line);
	}
	data->map.grid[i] = NULL;
	if (validate_no_content_after_map(fd) != 0)
		return (close(fd), -1);
	return (close(fd), 0);
}

int	parse_map_grid(t_data *data, int fd, char *file_path)
{
	int	player_found;

	close(fd);
	player_found = 0;
	if (calculate_map_dimensions(data, file_path) == -1)
		return (-1);
	if (allocate_map_grid(data) == -1)
		return (-1);
	if (load_map_content(data, file_path, &player_found) == -1)
		return (-1);
	if (data->debug_mode)
		print_detailed_map_info(data);
	if (!player_found)
		return (-1);
	return (0);
}
