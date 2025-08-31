/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_parser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:56:31 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 16:56:37 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

static int	skip_line_config(char *line, int *map_started)
{
	if (*map_started)
		return (0);
	if (is_config_line(line))
		return (1);
	if (has_map_characters(line))
		return (*map_started = 1, 0);
	return (1);
}

static int	calculate_map_dimensions(t_data *data, char *file_path)
{
	t_map_load	ml;

	ft_memset(&ml, 0, sizeof(t_map_load));
	ml.fd = open(file_path, O_RDONLY);
	if (ml.fd < 0)
		return (-1);
	while ((set(&ml.line, get_next_line(ml.fd))))
	{
		if (skip_line_config(ml.line, &ml.map_started))
		{
			safe_free((void **)&ml.line);
			continue ;
		}
		if (ml.map_started)
		{
			ml.j = 0;
			while (ml.line[ml.j] && ml.line[ml.j] != '\n')
				ml.j++;
			if (ml.j > data->map.width)
				data->map.width = ml.j;
			data->map.height++;
		}
		safe_free((void **)&ml.line);
	}
	return (safe_free((void **)&ml.line), close(ml.fd), data->map.height);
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
	safe_free((void **)&line);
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
			return (close(fd), -1);
		}
		safe_free((void **)&line);
	}
	return (close(fd), 0);
}

static int	process_player_char(t_data *data, char c, int i, int j, int *player_found)
{
	if (*player_found)
		return (ft_dprintf(STDERR_FILENO, ERROR_MULTIPLE_PLAYER), -1);
	return (initialize_player(data, i, j, c), *player_found = 1, 0);
}

static void	process_sprite_char(t_data *data, char c, int i, int j)
{
	if (!data->sprites)
	{
		data->sprites = (t_sprite *)safe_malloc(sizeof(t_sprite)
				* data->max_sprites, data);
		if (!data->sprites)
			return ;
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

static int	p_m_char(t_data *data, char *line, int i, int *player_found)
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
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_DATA), -1);
	data->map.grid = safe_malloc_array(data->map.height + 1,
			sizeof(char *), data);
	if (!data->map.grid)
		return (-1);
	if (data->debug_mode)
		printf_debug("Map dimensions detected: %d x %d\n",
			data->map.width, data->map.height);
	return (0);
}

static int	load_map_content(t_data *data, char *file_path, int *p)
{
	t_map_load	ml;

	ft_memset(&ml, 0, sizeof(t_map_load));
	ml.fd = open(file_path, O_RDONLY);
	if (ml.fd < 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_OPEN), -1);
	while ((set(&ml.line, get_next_line(ml.fd))) && ml.i < data->map.height)
	{
		if (skip_line_config(ml.line, &ml.map_started))
		{
			safe_free((void **)&ml.line);
			continue ;
		}
		if (ml.map_started)
		{
			debug_map_loading(ml.line, ml.i + 1, "loading");
			data->map.grid[ml.i] = safe_malloc(data->map.width + 1, data);
			if (!data->map.grid[ml.i] || p_m_char(data, ml.line, ml.i, p) == -1)
				return (safe_free((void **)&ml.line), close(ml.fd), -1);
			ml.i++;
		}
		safe_free((void **)&ml.line);
	}
	data->map.grid[ml.i] = NULL;
	return (safe_free((void **)&ml.line), validate_no_content_after_map(ml.fd));
}

int	parse_map_grid(t_data *data, int fd, char *file_path)
{
	int	player_found;

	close(fd);
	player_found = 0;
	if (calculate_map_dimensions(data, file_path) <= 0)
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
