/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 12:10:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 13:09:54 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || 
		c == 'E' || c == 'W' || c == 'D' || 
		(c >= '2' && c <= '9') || c == ' ');
}

int	validate_player_position(t_data *data)
{
	int	player_x;
	int	player_y;

	if (!data || !data->map.grid)
		return (1);
	
	player_x = (int)data->player.pos_x;
	player_y = (int)data->player.pos_y;
	
	// Check if player is on the actual edge of the map (first/last row/column)
	if (player_y == 0 || player_y == data->map.height - 1)
	{
		if (data->debug_mode)
			printf_debug("Player at edge: pos=(%d,%d), map_size=(%d,%d)\n", 
				player_x, player_y, data->map.width, data->map.height);
		return (1);
	}
	
	// Check if player is at the edge of the line (first/last non-space character)
	if (data->map.grid[player_y])
	{
		int line_len = ft_strlen(data->map.grid[player_y]);
		int first_non_space = 0;
		int last_non_space = line_len - 1;
		
		// Find first non-space character
		while (first_non_space < line_len && data->map.grid[player_y][first_non_space] == ' ')
			first_non_space++;
		
		// Find last non-space character
		while (last_non_space >= 0 && data->map.grid[player_y][last_non_space] == ' ')
			last_non_space--;
		
		// Check if player is at the edge of the actual map content
		if (player_x == first_non_space || player_x == last_non_space)
		{
			if (data->debug_mode)
				printf_debug("Player at edge: pos=(%d,%d), map_size=(%d,%d)\n", 
					player_x, player_y, data->map.width, data->map.height);
			return (1);
		}
	}
	
	return (0);
}

int	flood_fill_validation(t_data *data, int x, int y)
{
	// Check if we've gone outside the map matrix bounds
	if (x < 0 || x >= data->map.width || y < 0 || y >= data->map.height)
		return (1); // Out of bounds means not enclosed
	
	// Check if line exists
	if (!data->map.grid[y])
		return (1);
	
	// Check if position is beyond the line length
	if (x >= (int)ft_strlen(data->map.grid[y]))
		return (1); // Beyond line end means not enclosed
	
	char cell = data->map.grid[y][x];
	
	// If we hit a wall, we're safe
	if (cell == '1')
		return (0);
	
	// If we've already visited this cell, continue
	if (cell == 'V')
		return (0);
	
	// If we hit a space, check if it's at the border of the map
	if (cell == ' ')
	{
		// Check if this space is at the edge of the map (border)
		if (y == 0 || y == data->map.height - 1)
			return (1); // Space at top/bottom border is not enclosed
		
		// Check if this space is at the edge of the line content
		int line_len = ft_strlen(data->map.grid[y]);
		int first_non_space = 0;
		int last_non_space = line_len - 1;
		
		// Find first non-space character
		while (first_non_space < line_len && data->map.grid[y][first_non_space] == ' ')
			first_non_space++;
		
		// Find last non-space character
		while (last_non_space >= 0 && data->map.grid[y][last_non_space] == ' ')
			last_non_space--;
		
		// If the space is at the beginning or end of the line, it's a border
		if (x < first_non_space || x > last_non_space)
			return (1); // Space at line border is not enclosed
		
		// Otherwise, it's an internal space (void) which is acceptable
		return (0);
	}
	
	// If it's a walkable cell, mark it as visited and continue
	if (cell == '0' || cell == 'N' || cell == 'S' || cell == 'E' || 
		cell == 'W' || cell == 'D' || (cell >= '2' && cell <= '9'))
	{
		// Mark as visited
		data->map.grid[y][x] = 'V';
		
		// Recursively check all 4 directions
		if (flood_fill_validation(data, x + 1, y) != 0 ||
			flood_fill_validation(data, x - 1, y) != 0 ||
			flood_fill_validation(data, x, y + 1) != 0 ||
			flood_fill_validation(data, x, y - 1) != 0)
			return (1);
	}
	
	return (0);
}

void	restore_map_after_flood_fill(t_data *data)
{
	int	x;
	int	y;

	if (!data || !data->map.grid)
		return;
	
	for (y = 0; y < data->map.height; y++)
	{
		if (!data->map.grid[y])
			continue;
		for (x = 0; x < (int)ft_strlen(data->map.grid[y]); x++)
		{
			if (data->map.grid[y][x] == 'V')
				data->map.grid[y][x] = '0';
		}
	}
}

int	validate_map_walls(t_data *data)
{
	int	result;
	int	player_x;
	int	player_y;

	if (!data || !data->map.grid)
		return (1);
	
	// Check if map has minimum size (at least 3x3)
	if (data->map.width < 3 || data->map.height < 3)
	{
		if (data->debug_mode)
			printf_debug("Map too small: %dx%d\n", data->map.width, data->map.height);
		return (1);
	}
	
	// Check borders of the map - first and last rows
	for (int x = 0; x < data->map.width; x++)
	{
		// First row - check all positions
		if (data->map.grid[0])
		{
			if (x < (int)ft_strlen(data->map.grid[0]))
			{
				char cell = data->map.grid[0][x];
				if (cell != '1' && cell != ' ')
				{
					if (data->debug_mode)
						printf_debug("Invalid top border at (%d,0): '%c'\n", x, cell);
					return (1);
				}
			}
		}
		
		// Last row - check all positions
		if (data->map.grid[data->map.height - 1])
		{
			if (x < (int)ft_strlen(data->map.grid[data->map.height - 1]))
			{
				char cell = data->map.grid[data->map.height - 1][x];
				if (cell != '1' && cell != ' ')
				{
					if (data->debug_mode)
						printf_debug("Invalid bottom border at (%d,%d): '%c'\n", 
							x, data->map.height - 1, cell);
					return (1);
				}
			}
		}
	}
	
	// Check borders - first and last columns of each row
	for (int y = 0; y < data->map.height; y++)
	{
		if (!data->map.grid[y])
			continue;
		
		int line_len = ft_strlen(data->map.grid[y]);
		if (line_len == 0)
			continue;
		
		// First column (leftmost non-space character)
		int first_char_pos = 0;
		while (first_char_pos < line_len && data->map.grid[y][first_char_pos] == ' ')
			first_char_pos++;
		
		if (first_char_pos < line_len)
		{
			char cell = data->map.grid[y][first_char_pos];
			if (cell != '1')
			{
				if (data->debug_mode)
					printf_debug("Invalid left border at (%d,%d): '%c'\n", 
						first_char_pos, y, cell);
				return (1);
			}
		}
		
		// Last column (rightmost non-space character)
		int last_char_pos = line_len - 1;
		while (last_char_pos >= 0 && data->map.grid[y][last_char_pos] == ' ')
			last_char_pos--;
		
		if (last_char_pos >= 0)
		{
			char cell = data->map.grid[y][last_char_pos];
			if (cell != '1')
			{
				if (data->debug_mode)
					printf_debug("Invalid right border at (%d,%d): '%c'\n", 
						last_char_pos, y, cell);
				return (1);
			}
		}
	}
	
	// Use flood fill to check if all accessible areas are properly enclosed
	player_x = (int)data->player.pos_x;
	player_y = (int)data->player.pos_y;
	
	result = flood_fill_validation(data, player_x, player_y);
	
	// Restore the map after flood fill
	restore_map_after_flood_fill(data);
	
	if (result != 0 && data->debug_mode)
		printf_debug("Flood fill validation failed - map not properly enclosed\n");
	
	return (result);
}
