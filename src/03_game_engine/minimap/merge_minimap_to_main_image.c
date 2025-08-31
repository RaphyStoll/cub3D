/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_minimap_to_main_image.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:45:10 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:45:36 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	get_minimap_pixel_color(t_data *data, int i, int j)
{
	int	index;

	index = j * data->minimap_img.line_length
		+ i * (data->minimap_img.bits_per_pixel / 8);
	return (*(unsigned int *)(data->minimap_img.addr + index));
}

static void	blend_minimap_pixel(t_data *data, int i, int j)
{
	int		dest_x;
	int		dest_y;
	int		color;
	double	alpha;

	dest_x = WIN_WIDTH - MINIMAP_SIZE - 10 + i;
	dest_y = 10 + j;
	color = get_minimap_pixel_color(data, i, j);
	alpha = get_alpha_from_color(color);
	if (alpha > 0.01 && color != 0x00000000)
		pixel_put_blend(&data->img, (t_pixel){dest_x, dest_y, color, alpha});
}

void	merge_minimap_to_main_image(t_data *data)
{
	int	i;
	int	j;

	i = -1;
	while (++i < MINIMAP_SIZE)
	{
		j = -1;
		while (++j < MINIMAP_SIZE)
			blend_minimap_pixel(data, i, j);
	}
}
