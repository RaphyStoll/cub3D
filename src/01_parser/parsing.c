/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 19:23:21 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:23:47 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	process_map_file(t_data *data, char *filename, \
	char **first_map_line)
{
	int	fd;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Could not open file %s\n", filename);
		return (1);
	}
	if (parse_map_config(data, fd) != 0)
	{
		close(fd);
		return (1);
	}
	*first_map_line = get_first_map_line(fd);
	if (!(*first_map_line))
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_VALID);
		close(fd);
		return (1);
	}
	count_map_dimensions(data, fd, *first_map_line);
	close(fd);
	return (0);
}

int	parse_map_from_file(t_data *data, char *filename)
{
	char	*first_map_line;
	int		fd;

	if (data->debug_mode)
		printf_debug("=== Starting map file parsing ===\n");
	initialize_map_data(data);
	if (process_map_file(data, filename, &first_map_line) != 0)
		return (1);
	if (data->debug_mode)
		printf_debug("Found map start: %s\n", first_map_line);
	if (data->debug_mode)
		printf_debug("Map dimensions: %d x %d\n", data->map.width, \
			data->map.height);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_OPEN);
		safe_free((void **)&first_map_line);
		return (1);
	}
	find_map_start_position(fd, first_map_line);
	load_map_from_stream(data, fd, first_map_line);
	if (data->debug_mode)
		print_detailed_map_info(data);
	return (close(fd), 0);
}
