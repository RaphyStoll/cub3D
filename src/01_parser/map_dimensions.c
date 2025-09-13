/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_dimensions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 20:20:28 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 19:16:36 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	count_map_dimensions(t_data *data, int fd, char *first_line)
{
	char	*line;
	int		line_len;

	data->map.height = 1;
	line_len = 0;
	while (first_line[line_len] && first_line[line_len] != '\n')
		line_len++;
	data->map.width = line_len;
	while ((set(&line, get_next_line(fd))))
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

int	load_map_from_stream(t_data *data, int fd, char *first_line)
{
	char	*line;
	int		i;
	char	*newline;

	if (data->map.grid)
		free_2d_array(&data->map.grid);
	data->map.grid = (char **)safe_malloc(sizeof(char *)
			* (data->map.height + 1), data);
	newline = ft_strchr(first_line, '\n');
	if (newline)
		*newline = '\0';
	data->map.grid[0] = first_line;
	i = 1;
	while (i < data->map.height && (set(&line, get_next_line(fd))))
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

int	find_map_start_position(int fd, char *first_map_line)
{
	char	*line;
	int		matches;
	int		first_line_len;

	first_line_len = ft_strlen(first_map_line);
	if (ft_strchr(first_map_line, '\n'))
		first_line_len--;
	while ((set(&line, get_next_line(fd))))
	{
		matches = 0;
		while (first_map_line[matches] && line[matches]
			&& first_map_line[matches] == line[matches])
			matches++;
		safe_free((void **)&line);
		if (matches > 0 && matches == first_line_len)
			break ;
	}
	return (0);
}
