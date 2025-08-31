/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_wall_validation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:24:36 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 16:24:42 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_map_prechecks(t_data *data);
static int	handle_no_zeros(t_data *data);
static int	check_map_minimum_size(t_data *data);
static int	handle_flood_fill(t_data *data, int zero_total, int zero_visited);

/**
 * @brief Validates the walls of the map using flood fill algorithm
 * @param data Game data structure
 * @return 0 if valid, 1 if invalid
 */
int	validate_map_walls(t_data *data)
{
	int	zero_total;
	int	zero_visited;
	int	x;
	int	y;

	printf_debug("=== MAP BEFORE SAVE ===\n");
	print_map_debug(data);
	data->map.backup = backup_map_grid(data);
	if (!data->map.backup)
		return (1);
	if (validate_map_prechecks(data))
		return (1);
	zero_total = count_total_zeros(data, &x, &y);
	if (zero_total == 0)
		return (handle_no_zeros(data));
	zero_visited = 0;
	while (zero_total > 0)
	{
		zero_visited += flood_fill_count(data, x, y);
		zero_total = count_total_zeros(data, &x, &y);
	}
	return (handle_flood_fill(data, zero_total, zero_visited));
}

static int	validate_map_prechecks(t_data *data)
{
	if (!data || !data->map.grid)
		return (1);
	if (check_map_minimum_size(data))
		return (1);
	if (validate_border_rows(data))
		return (1);
	if (validate_border_columns(data))
		return (1);
	return (0);
}

static int	handle_no_zeros(t_data *data)
{
	free_map_backup(data->map.backup, data->map.height);
	return (0);
}

static int	handle_flood_fill(t_data *data, int zero_total, int zero_visited)
{
	printf_debug("Map after floodfill\n");
	print_map_debug(data);
	restore_map_after_flood_fill(data, data->map.backup);
	free_map_backup(data->map.backup, data->map.height);
	printf_debug("=== MAP AFTER RESTORE ===\n");
	print_map_debug(data);
	if (zero_visited == 0)
		return (0);
	if (zero_total == 0 && zero_visited > 0)
		return (0);
	return (1);
}

static int	check_map_minimum_size(t_data *data)
{
	if (data->map.width < 3 || data->map.height < 3)
	{
		if (data->debug_mode)
			printf_debug("Map too small: %dx%d\n",
				data->map.width, data->map.height);
		return (1);
	}
	return (0);
}
