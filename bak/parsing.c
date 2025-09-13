/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 20:53:28 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 20:53:40 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	process_map_file(t_data *data, char **first_map_line)
{
	if (parse_map_config(data) != 0)
		return (1);
	*first_map_line = get_first_map_line(data);
	if (!(*first_map_line))
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_VALID), 1);
	count_map_dimensions(data, *first_map_line);
	return (0);
}

int	parse_map_from_file(t_data *data)
{
	char	*first_map_line;

	if (data->debug_mode)
		printf_debug("=== Starting map file parsing ===\n");
	initialize_map_data(data);
	if (process_map_file(data, &first_map_line) != 0)
		return (1);
	if (data->debug_mode)
		printf_debug("Found map start: %s\n", first_map_line);
	if (data->debug_mode)
		printf_debug("Map dimensions: %d x %d\n", data->map.width,
			data->map.height);
	find_map_start_position(first_map_line);
	load_map_from_stream(data,first_map_line);
	if (data->debug_mode)
		print_detailed_map_info(data);
	return (0);
}
