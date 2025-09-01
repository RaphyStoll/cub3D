/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_pixel_drawer.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:58:53 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 14:59:08 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_sprite_column(t_data *data, t_img *texture,
				t_sprite_params *params, t_sprite_column c);

void	draw_sprite_pixels(t_data *data, t_img *texture,
	t_sprite_params *params, double transform_y)
{
	int	stripe;

	stripe = params->draw_start_x;
	while (stripe < params->draw_end_x)
	{
		draw_sprite_column(data, texture, params,
			(t_sprite_column){stripe, transform_y});
		stripe++;
	}
}

static void	draw_sprite_column(t_data *data, t_img *texture,
	t_sprite_params *params, t_sprite_column c)
{
	int	tex_x;
	int	tex_y;
	int	color;
	int	y;

	tex_x = (int)(256 * (c.stripe - (-params->sprite_width / 2
					+ params->sprite_screen_x)) * texture->width
			/ params->sprite_width) / 256;
	if (c.transform_y > 0 && c.stripe >= 0 && c.stripe < WIN_WIDTH
		&& c.transform_y < data->z_buffer[c.stripe])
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
				put_pixel(&data->img, c.stripe, y, color);
			y++;
		}
	}
}
