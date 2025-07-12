/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear_minimap.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:30:41 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 18:44:27 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Clear the minimap image by filling with transparent black
 *
 * Iterates through each pixel of the minimap image and sets it to
 * a fully transparent black color (0x00000000).
 *
 * @param data Game data structure containing the minimap image
 */
void	clear_minimap(t_data *data)
{
	int	i;
	int	j;
	int	size;

	size = MINIMAP_SIZE;
	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			my_mlx_pixel_put(&data->minimap_img, i, j, 0x00000000);
			j++;
		}
		i++;
	}
}
