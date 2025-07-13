/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_drawer.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:13:29 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 19:17:44 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	render_sprite_pixels(t_data *data, t_img *texture, int stripe,
	int *draw_params, char sprite_type)
{
	int	y;
	int	tex_y;
	int	color;
	double	alpha;

	y = draw_params[3];
	while (y < draw_params[4])
	{
		tex_y = ((y - draw_params[6] + draw_params[0] / 2)
				* texture->height) / draw_params[0];
		color = *(unsigned int *)(texture->addr + (tex_y
					* texture->line_length + (draw_params[7]
						* (texture->bits_per_pixel / 8))));
		if ((color & 0x00FFFFFF) != 0)
		{
			if (sprite_type == '2')
				alpha = SPRITE_2_TRANSPARENCY;
			else if (sprite_type == '3')
				alpha = SPRITE_3_TRANSPARENCY;
			else
				alpha = 1.0;
			
			if (alpha < 1.0)
				my_mlx_pixel_put_blend(&data->img, stripe, y, color, alpha);
			else
				my_mlx_pixel_put(&data->img, stripe, y, color);
		}
		y++;
	}
}

static void	render_sprite_column(t_data *data, t_img *texture,
	int stripe, int *draw_params, char sprite_type)
{
	int	tex_x;

	tex_x = (int)(256 * (stripe - draw_params[2])
			* texture->width / draw_params[1]) / 256;
	draw_params[7] = tex_x;
	if (draw_params[5] > 0 && stripe >= 0 && stripe < WIN_WIDTH
		&& draw_params[5] < data->z_buffer[stripe])
	{
		render_sprite_pixels(data, texture, stripe, draw_params, sprite_type);
	}
}

void	draw_sprite_from_texture(t_data *data, t_sprite *sprite)
{
	t_img	*texture;
	double	transform_x;
	double	transform_y;
	int		draw_params[8];
	int		stripe;
	int		stripe_end;

	texture = get_sprite_texture(data, sprite->type);
	if (!texture || !texture->img)
	{
		printf_debug("Skipping sprite of type '%c' - no texture available\n",
			sprite->type);
		return ;
	}
	calculate_sprite_transform(data, sprite, &transform_x, &transform_y);
	setup_draw_params(sprite, transform_x, transform_y, draw_params);

	if (draw_params[2] < 0)
		stripe = 0;
	else
		stripe = draw_params[2];

	stripe_end = draw_params[2] + draw_params[1];
	if (stripe_end >= WIN_WIDTH)
		stripe_end = WIN_WIDTH - 1;

	while (stripe < stripe_end)
	{
		render_sprite_column(data, texture, stripe, draw_params, sprite->type);
		stripe++;
	}
}
