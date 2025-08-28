/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reset_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 16:56:57 by blucken           #+#    #+#             */
/*   Updated: 2025/08/27 16:57:14 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
Contract:
- Input: data with data->map_file_path set
- Behavior: reload the map and re-init the game without exiting the process.
- Error modes: if path missing or parsing fails, print error; keep previous state if possible.
*/

static int reparse_map(t_data *data)
{
	if (!data->map_file_path)
		return (ft_dprintf(STDERR_FILENO, "Error: no map file path to reset\n"), 1);
	if (parse_map(data, data->map_file_path) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_PARSING), 1);
	return (0);
}

void	reset_game(t_data *data)
{
	char *map_path;

	map_path = NULL;
	if (data->map_file_path)
		map_path = ft_strdup(data->map_file_path);
	cleanup(data);
	init_data(data);
	if (map_path)
	{
		data->map_file_path = map_path;
		if (reparse_map(data) != 0)
			return ;
	}
	key_hook(data);
}
