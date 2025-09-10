/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_parser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:16:07 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 19:17:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

static int	allocate_map_grid(t_data *data)
{
	if (data->map.grid)
		free_2d_array(&data->map.grid);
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
