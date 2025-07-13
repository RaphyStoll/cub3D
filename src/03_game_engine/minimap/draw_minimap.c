/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_minimap.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:56:12 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 13:43:41 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	get_cell_color(char cell_type)
{
	if (cell_type == '1')
		return (0xFF0022FF);
	else if (cell_type == '0')
		return (0xFFFF22FF);
	else if (cell_type == 'D')
		return (0xFFFF22FF);
	else if (cell_type == 'M')
		return (0xFF808080); // Gray color for mirrors
	return (0xFFFF22FF);
}

static void	draw_minimap_cells(t_data *data, int view_radius,
		double player_x, double player_y)
{
	int		x;
	int		y;
	char	cell_type;

	y = (int)player_y - view_radius - 1;
	while (++y <= (int)player_y + view_radius)
	{
		x = (int)player_x - view_radius - 1;
		while (++x <= (int)player_x + view_radius)
		{
			if (!is_valid_map_position(data, x, y, view_radius))
				continue ;
			cell_type = data->map.grid[y][x];
			if (cell_type == '1' || cell_type == '0' || cell_type == 'D' || cell_type == 'M')
				draw_rotated_cell(data, x, y, get_cell_color(cell_type),
					view_radius);
		}
	}
}

static void	draw_minimap_elements(t_data *data)
{
	draw_player_marker(data);
	apply_minimap_fade(data);
	merge_minimap_to_main_image(data);
}

void	draw_minimap(t_data *data)
{
	int		view_radius;
	double	player_x;
	double	player_y;

	if (!data->minimap_enabled)
		return ;
	view_radius = MINIMAP_RADIUS;
	clear_minimap(data);
	player_x = floor(data->player.pos_x);
	player_y = floor(data->player.pos_y);
	draw_minimap_cells(data, view_radius, player_x, player_y);
	draw_minimap_elements(data);
}
