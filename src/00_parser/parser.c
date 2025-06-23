/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:49:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/23 14:49:00 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"
#include "ft_debug.h"
#include "types.h"
#include <stdlib.h>
#include <unistd.h>

bool	parser(const char *filename, t_data *data)
{
	t_map_data	*map_data;

	map_data = parse_map(filename);
	if (!map_data)
		return (false);
	data->map = map_data->map;
	map_data->map = NULL;
	free_map_data(map_data);
	return (true);
}

static t_map_data	*init_map_data(void)
{
	t_map_data	*data;

	data = (t_map_data *)ft_calloc(1, sizeof(t_map_data));
	if (!data)
		return (NULL);
	data->north_texture = NULL;
	data->south_texture = NULL;
	data->west_texture = NULL;
	data->east_texture = NULL;
	data->map = NULL;
	data->width = 0;
	data->height = 0;
	data->player_x = -1;
	data->player_y = -1;
	data->player_dir = 0;
	return (data);
}

static int	process_line(char *line, t_map_data *data, int *map_started)
{
	if (ft_str_only_spaces(line))
		return (1);
	if (ft_strncmp(line, "NO ", 3) == 0)
		return (parse_texture_path(line + 3, &data->north_texture));
	else if (ft_strncmp(line, "SO ", 3) == 0)
		return (parse_texture_path(line + 3, &data->south_texture));
	else if (ft_strncmp(line, "WE ", 3) == 0)
		return (parse_texture_path(line + 3, &data->west_texture));
	else if (ft_strncmp(line, "EA ", 3) == 0)
		return (parse_texture_path(line + 3, &data->east_texture));
	else if (ft_strncmp(line, "F ", 2) == 0)
		return (parse_color(line + 2, &data->floor_color));
	else if (ft_strncmp(line, "C ", 2) == 0)
		return (parse_color(line + 2, &data->ceiling_color));
	else if (is_map_line(line))
	{
		*map_started = 1;
		return (1);
	}
	else
	{
		print_debug("Invalid line: %s\n", line);
		return (0);
	}
}

static int	process_first_pass(int fd, t_map_data *data)
{
	char	*line;
	int		map_started;

	map_started = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		ft_cancel_newline_at_end(line);
		if (map_started && !is_map_line(line) && !ft_str_only_spaces(line))
		{
			printf_debug("Configuration after map start not allowed: %s\n", line);
			free(line);
			return (0);
		}
		if (!process_line(line, data, &map_started))
		{
			free(line);
			return (0);
		}
		free(line);
	}
	return (1);
}

static int	skip_to_map(int fd)
{
	char	*line;

	while ((line = get_next_line(fd)) != NULL)
	{
		ft_cancel_newline_at_end(line);
		if (is_map_line(line))
		{
			free(line);
			return (1);
		}
		free(line);
	}
	return (0);
}

t_map_data	*parse_map(const char *filename)
{
	t_map_data	*data;
	int			fd;

	printf_debug("Parsing map file: %s\n", filename);
	data = init_map_data();
	if (!data)
		return (NULL);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		printf_debug("Failed to open file %s\n", filename);
		free_map_data(data);
		return (NULL);
	}
	if (!process_first_pass(fd, data))
	{
		close(fd);
		free_map_data(data);
		return (NULL);
	}
	close(fd);
	fd = open(filename, O_RDONLY);
	if (fd < 0 || !skip_to_map(fd))
	{
		free_map_data(data);
		if (fd >= 0)
			close(fd);
		return (NULL);
	}
	data->map = read_map_grid(fd, &data->height, &data->width);
	close(fd);
	if (!data->map || !validate_map(data->map, data))
	{
		free_map_data(data);
		return (NULL);
	}
	printf_debug("Map parsing successful\n");
	return (data);
}

void	free_map_data(t_map_data *data)
{
	int	i;

	if (!data)
		return ;
	free(data->north_texture);
	free(data->south_texture);
	free(data->west_texture);
	free(data->east_texture);
	if (data->map)
	{
		i = 0;
		while (i < data->height)
		{
			free(data->map[i]);
			i++;
		}
		free(data->map);
	}
	free(data);
}
