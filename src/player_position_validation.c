/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_position_validation.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 00:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/01/28 00:00:00 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Static function prototypes */
static int	is_player_at_map_edge(t_data *data, int player_x, int player_y);
static int	find_line_boundaries(char *line, int *first_non_space, int *last_non_space);
static int	is_player_at_line_edge(t_data *data, int player_x, int player_y);

/**
 * @brief Validates that the player is not at the edge of the map
 * @param data Game data structure
 * @return 0 if valid position, 1 if at edge
 */
int	validate_player_position(t_data *data)
{
	int	player_x;
	int	player_y;

	if (!data || !data->map.grid)
		return (1);
	player_x = (int)data->player.pos_x;
	player_y = (int)data->player.pos_y;
	if (is_player_at_map_edge(data, player_x, player_y))
		return (1);
	if (is_player_at_line_edge(data, player_x, player_y))
		return (1);
	return (0);
}

static int	is_player_at_map_edge(t_data *data, int player_x, int player_y)
{
	if (player_y == 0 || player_y == data->map.height - 1)
	{
		if (data->debug_mode)
			printf_debug("Player at edge: pos=(%d,%d), map_size=(%d,%d)\n", 
				player_x, player_y, data->map.width, data->map.height);
		return (1);
	}
	return (0);
}

static int	find_line_boundaries(char *line, int *first_non_space, int *last_non_space)
{
	int	line_len;

	line_len = ft_strlen(line);
	*first_non_space = 0;
	*last_non_space = line_len - 1;
	while (*first_non_space < line_len && line[*first_non_space] == ' ')
		(*first_non_space)++;
	while (*last_non_space >= 0 && line[*last_non_space] == ' ')
		(*last_non_space)--;
	return (line_len);
}

static int	is_player_at_line_edge(t_data *data, int player_x, int player_y)
{
	int	first_non_space;
	int	last_non_space;

	if (!data->map.grid[player_y])
		return (1);
	find_line_boundaries(data->map.grid[player_y], &first_non_space, &last_non_space);
	if (player_x == first_non_space || player_x == last_non_space)
	{
		if (data->debug_mode)
			printf_debug("Player at edge: pos=(%d,%d), map_size=(%d,%d)\n", 
				player_x, player_y, data->map.width, data->map.height);
		return (1);
	}
	return (0);
}
