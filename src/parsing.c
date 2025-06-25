/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:54:55 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:54:55 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*get_first_map_line(int fd)
{
	char	*line;

	while ((line = get_next_line(fd)) != NULL)
	{
		if (line[0] == '\n' || line[0] == '\0')
		{
			safe_free((void **)&line);
			continue ;
		}
		int i = 0;
		int is_map_line = 1;
		while (line[i] && line[i] != '\n')
		{
			if (line[i] != '0' && line[i] != '1' && line[i] != ' ' && \
				!ft_strchr("NSEW", line[i]) && line[i] != '\t')
			{
				is_map_line = 0;
				break ;
			}
			i++;
		}
		if (is_map_line)
			return (line);
		safe_free((void **)&line);
	}
	return (NULL);
}

static int	count_map_dimensions(t_data *data, int fd, char *first_line)
{
	char	*line;
	int		line_len;

	data->map.height = 1;
	line_len = 0;
	while (first_line[line_len] && first_line[line_len] != '\n')
		line_len++;
	data->map.width = line_len;
	while ((line = get_next_line(fd)) != NULL)
	{
		debug_map_loading(line, data->map.height + 1, "count");
		if (line[0] == '\n' || line[0] == '\0')
		{
			safe_free((void **)&line);
			break ;
		}
		data->map.height++;
		line_len = 0;
		while (line[line_len] && line[line_len] != '\n')
			line_len++;
		if (line_len > data->map.width)
			data->map.width = line_len;
		safe_free((void **)&line);
	}
	return (0);
}

static int	load_map_content(t_data *data, int fd, char *first_line)
{
	char	*line;
	int		i;

	data->map.grid = (char **)safe_malloc(sizeof(char *) * (data->map.height + 1), data);
	char *newline = ft_strchr(first_line, '\n');
	if (newline)
		*newline = '\0';
	data->map.grid[0] = first_line;
	i = 1;
	while (i < data->map.height && (line = get_next_line(fd)) != NULL)
	{
		debug_map_loading(line, i + 1, "loading");
		newline = ft_strchr(line, '\n');
		if (newline)
			*newline = '\0';
		data->map.grid[i] = line;
		i++;
	}
	data->map.grid[i] = NULL;
	return (0);
}

int	parse_map_from_file(t_data *data, char *filename)
{
	int		fd;
	char	*first_map_line;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		printf("Error: Could not open file %s\n", filename);
		return (1);
	}
	if (data->debug_mode)
		printf_debug("=== Starting map file parsing ===\n");
	data->map.width = 0;
	data->map.height = 0;
	data->map.grid = NULL;
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->map.has_floor_texture = 0;
	data->map.has_ceiling_texture = 0;
	if (parse_map_config(data, fd) != 0)
	{
		close(fd);
		return (1);
	}
	first_map_line = get_first_map_line(fd);
	if (!first_map_line)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_VALID);
		close(fd);
		return (1);
	}
	if (data->debug_mode)
		printf_debug("Found map start: %s\n", first_map_line);
	count_map_dimensions(data, fd, first_map_line);
	close(fd);
	if (data->debug_mode)
		printf_debug("Map dimensions: %d x %d\n", data->map.width, data->map.height);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_OPEN);
		safe_free((void **)&first_map_line);
		return (1);
	}
	char *line;
	while ((line = get_next_line(fd)) != NULL)
	{
		int matches = 0;
		int first_line_len = ft_strlen(first_map_line);
		if (ft_strchr(first_map_line, '\n'))
			first_line_len--;
		for (int i = 0; first_map_line[i] && line[i]; i++)
		{
			if (first_map_line[i] == line[i])
				matches++;
			else
				break ;
		}
		safe_free((void **)&line);
		if (matches > 0 && matches == first_line_len)
			break ;
	}
	load_map_content(data, fd, first_map_line);
	close(fd);
	if (data->debug_mode)
		print_detailed_map_info(data);
	return (0);
}

