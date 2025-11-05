/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_parser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 20:45:37 by blucken           #+#    #+#             */
/*   Updated: 2025/11/05 15:00:55 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	calculate_map_dimensions(t_data *data);
static int	allocate_map_grid(t_data *data);

int	parse_map_grid(t_data *data)
{
	int	player_found;

	player_found = 0;
	if (calculate_map_dimensions(data) <= 0)
		return (-1);
	if (allocate_map_grid(data) == -1)
		return (-1);
	if (load_map_content(data, &player_found) == -1)
		return (-1);
	if (data->debug_mode)
		print_detailed_map_info(data);
	if (!player_found)
		return (-1);
	return (0);
}

static int	calculate_map_dimensions(t_data *data)
{
	t_map_load	ml;

	ml.index = -1;
	ft_memset(&ml, 0, sizeof(t_map_load));

	while (data->cub_file[++ml.index])
	{
		if (skip_line_config(data->cub_file[ml.index], &ml.map_started))
		{
			printf_debug("LINE SKIPPED %s", data->cub_file[ml.index]);
			continue ;
		}
		if (ml.map_started)
		{
			ml.j = 0;
			while (data->cub_file[ml.index][ml.j] &&
				data->cub_file[ml.index][ml.j] != '\n')
				ml.j++;
			if (ml.j > data->map.width)
				data->map.width = ml.j;
			data->map.height++;
			printf_debug("LINE READ %s", data->cub_file[ml.index]);
		}
	}
	return (data->map.height);
}

static int	allocate_map_grid(t_data *data)
{
	if (data->map.grid)
		free_2d_array(&data->map.grid);
	if (data->map.height == 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_DATA), -1);
	if (!set(&data->map.grid, safe_malloc_array(data->map.height + 1,
				sizeof(char *), data)))
		return (ft_dprintf(STDERR_FILENO, ERROR_MALLOC), -1);
	if (data->debug_mode)
		printf_debug("Map dimensions detected: %d x %d\n",
			data->map.width, data->map.height);
	return (0);
}
