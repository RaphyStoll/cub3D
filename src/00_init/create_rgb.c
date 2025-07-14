/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_rgb.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 11:04:58 by blucken           #+#    #+#             */
/*   Updated: 2025/07/14 23:01:59 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	create_rgb(int r, int g, int b)
{
	int	color;

	if (r < 0)
		r = 0;
	else if (r > 255)
		r = 255;
	if (g < 0)
		g = 0;
	else if (g > 255)
		g = 255;
	if (b < 0)
		b = 0;
	else if (b > 255)
		b = 255;
	if (DEBUG_AA)
		printf("Creating RGB color: R=%d, G=%d, B=%d\n", r, g, b);
	color = ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
	if (DEBUG_AA)
		printf("Resulting color: 0x%X\n", color);
	return (color);
}
