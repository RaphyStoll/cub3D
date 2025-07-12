/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compute_draw_limits.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:17:14 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 21:03:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "cub3d.h"

/**
 * @brief Computes the starting and ending limits for drawing a vertical line
 * 
 * @param line_height The height of the line to draw
 * @param screen_height The height of the screen
 * @param draw_start A pointer to the variable that will hold the starting limit
 * @param draw_end A pointer to the variable that will hold the ending limit
 */
void	compute_draw_limits(int line_height, int screen_height,
	int *draw_start, int *draw_end)
{
	*draw_start = -line_height / 2 + screen_height / 2;
	if (*draw_start < 0)
		*draw_start = 0;
	*draw_end = line_height / 2 + screen_height / 2;
	if (*draw_end >= screen_height)
		*draw_end = screen_height - 1;
}
