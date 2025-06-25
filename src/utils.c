/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:39:15 by blucken           #+#    #+#             */
/*   Updated: 2025/06/25 18:39:19 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	create_rgb(int r, int g, int b)
{
	int	color;

	r = (r < 0) ? 0 : ((r > 255) ? 255 : r);
	g = (g < 0) ? 0 : ((g > 255) ? 255 : g);
	b = (b < 0) ? 0 : ((b > 255) ? 255 : b);
	printf_debug("Creating RGB color: R=%d, G=%d, B=%d\n", r, g, b);
	color = ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
	printf_debug("Resulting color: 0x%X\n", color);
	return (color);
}
