/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_debug.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 14:20:42 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 16:18:04 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	validate_colors(t_data *data)
{
	int	valid;

	valid = 1;
	if (!data || !DEBUG_MODE)
		return (0);
	printf_debug("\n=== Color validation ===\n");
	if (data->map.floor_color == -1)
	{
		printf_debug("ERROR: Floor color not initialized\n");
		valid = 0;
	}
	else
		debug_color_values(data->map.floor_color, "floor");
	if (data->map.ceiling_color == -1)
	{
		printf_debug("ERROR: Ceiling color not initialized\n");
		valid = 0;
	}
	else
		debug_color_values(data->map.ceiling_color, "ceiling");
	if (data->map.floor_color == data->map.ceiling_color
		&& data->map.floor_color != -1)
		ft_printf("WARNING: Floor and ceiling colors are identical\n");
	printf_debug("=================================\n\n");
	return (valid);
}

void	test_color_implementation(void)
{
	int			colors[8];
	int			i;
	int			test_color;
	const char	*color_names[8] = {
		"Red", "Green", "Blue", "Yellow", "Magenta", "Cyan", "White", "Black"};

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
	i = -1;
	test_color = (255 << 16) | (128 << 8) | 64;
	while (++i < 8)
		debug_color_values(colors[i], color_names[i]);
	printf_debug("\nRGB to int conversion test:\n");
	debug_color_values(test_color, "Test (R:255, G:128, B:64)");
}
