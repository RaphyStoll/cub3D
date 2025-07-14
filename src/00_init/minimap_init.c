/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:15:55 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 16:16:08 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"
#include "../includes/platform.h"

/**
 * Initialize minimap settings
 * @param data Game data
 */
void	init_minimap(t_data *data)
{
	if (!data)
		return ;
	data->minimap_enabled = 1;
	data->minimap_img.img = mlx_new_image(data->mlx,
			MINIMAP_SIZE, MINIMAP_SIZE);
	data->minimap_img.addr = mlx_get_data_addr(data->minimap_img.img,
			&data->minimap_img.bits_per_pixel,
			&data->minimap_img.line_length,
			&data->minimap_img.endian);
	data->minimap_img.width = MINIMAP_SIZE;
	data->minimap_img.height = MINIMAP_SIZE;
	if (data->debug_mode)
		printf("Minimap initialized\n");
}

/**
 * Clean up minimap resources
 * @param data Game data
 */
void	cleanup_minimap(t_data *data)
{
	if (data && data->mlx && data->minimap_img.img)
	{
		mlx_destroy_image(data->mlx, data->minimap_img.img);
		data->minimap_img.img = NULL;
	}
}
