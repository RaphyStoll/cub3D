/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_debug.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:17:31 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:18:14 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	validate_colors(t_data *data)
{
	int	valid;

	valid = 1;
	if (!data)
		return (0);
	if (DEBUG_MODE)
		printf_debug("\n=== Color validation ===\n");
	if (data->map.floor_color == -1)
	{
		if (DEBUG_MODE)
			printf_debug("ERROR: Floor color not initialized\n");
		valid = 0;
	}
	else
		debug_color_values(data->map.floor_color, "floor");

	if (data->map.ceiling_color == -1)
	{
		if (DEBUG_MODE)
			printf_debug("ERROR: Ceiling color not initialized\n");
		valid = 0;
	}
	else
		debug_color_values(data->map.ceiling_color, "ceiling");
	if (data->map.floor_color == data->map.ceiling_color 
		&& data->map.floor_color != -1)
	{
		if (DEBUG_MODE)
			printf("WARNING: Floor and ceiling colors are identical\n");
	}

	if (DEBUG_MODE)
		printf_debug("=================================\n\n");
	return (valid);
}

void	test_color_implementation(void)
{
	int	colors[8];
	int	i;

	if (!DEBUG_MODE)
		return ;
	printf_debug("\n=== Color implementation test ===\n");

	colors[0] = 0xFF0000;
	colors[1] = 0x00FF00;
	colors[2] = 0x0000FF;
	colors[3] = 0xFFFF00;
	colors[4] = 0xFF00FF;
	colors[5] = 0x00FFFF;
	colors[6] = 0xFFFFFF;
	colors[7] = 0x000000;
	const char *color_names[8] = {
		"Red", "Green", "Blue", "Yellow", "Magenta", "Cyan", "White", "Black"
	};
	i = 0;
	while (i < 8)
	{
		debug_color_values(colors[i], color_names[i]);
		i++;
	}
	printf_debug("\nRGB to int conversion test:\n");
	int test_color = (255 << 16) | (128 << 8) | 64;
	debug_color_values(test_color, "Test (R:255, G:128, B:64)");
	printf_debug("=====================================\n\n");
}
