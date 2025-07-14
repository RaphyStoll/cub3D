/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_pixel_drawer.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:14:58 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:15:51 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_sprite_column(t_data *data, t_img *texture,
	t_sprite_params *params, int stripe, double transform_y)
{
	int	tex_x;
	int	tex_y;
	int	color;
	int	y;

	tex_x = (int)(256 * (stripe - (-params->sprite_width / 2
					+ params->sprite_screen_x)) * texture->width
			/ params->sprite_width) / 256;
	if (transform_y > 0 && stripe >= 0 && stripe < WIN_WIDTH
		&& transform_y < data->z_buffer[stripe])
	{
		y = params->draw_start_y;
		while (y < params->draw_end_y)
		{
			tex_y = ((y - (WIN_HEIGHT / 2 + params->v_move_screen)
						+ params->sprite_height / 2) * texture->height)
				/ params->sprite_height;
			color = *(unsigned int *)(texture->addr + (tex_y
						* texture->line_length + tex_x
						* (texture->bits_per_pixel / 8)));
			if ((color & 0x00FFFFFF) != 0)
				my_mlx_pixel_put(&data->img, stripe, y, color);
			y++;
		}
	}
}

void	draw_sprite_pixels(t_data *data, t_img *texture,
	t_sprite_params *params, double transform_y)
{
	int	stripe;

	stripe = params->draw_start_x;
	while (stripe < params->draw_end_x)
	{
		draw_sprite_column(data, texture, params, stripe, transform_y);
		stripe++;
	}
}
