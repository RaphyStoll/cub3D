/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_drawer.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:55:51 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 14:55:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	render_sprite_pixels(t_data *data, t_img *texture, t_sprite_pxl p);
static void	render_sprite_column(t_data *data, t_img *texture, t_sprite_pxl p);

void	draw_sprite_from_texture(t_data *data, t_sprite *sprite)
{
	t_sprite_draw	s;

	s.texture = get_sprite_texture(data, sprite->type);
	if (!s.texture || !s.texture->img)
	{
		printf_debug("Skipping sprite of type '%c' - no texture available\n",
			sprite->type);
		return ;
	}
	calculate_sprite_transform(data, sprite, &s.transform_x, &s.transform_y);
	setup_draw_params(sprite, s.transform_x, s.transform_y, s.draw_params);
	if (s.draw_params[2] < 0)
		s.stripe = 0;
	else
		s.stripe = s.draw_params[2];
	s.stripe_end = s.draw_params[2] + s.draw_params[1];
	if (s.stripe_end >= WIN_WIDTH)
		s.stripe_end = WIN_WIDTH - 1;
	while (s.stripe < s.stripe_end)
	{
		render_sprite_column(data, s.texture,
			(t_sprite_pxl){s.stripe, s.draw_params, sprite->type});
		s.stripe++;
	}
}

static void	render_sprite_pixels(t_data *data, t_img *texture, t_sprite_pxl p)
{
	t_sprite_render	s;

	s.alpha = 1.0;
	s.y = p.draw_params[3];
	while (s.y < p.draw_params[4])
	{
		s.tex_y = ((s.y - p.draw_params[6] + p.draw_params[0] / 2)
				* texture->height) / p.draw_params[0];
		s.color = *(unsigned int *)(texture->addr + (s.tex_y
					* texture->line_length + (p.draw_params[7]
						* (texture->bits_per_pixel / 8))));
		if ((s.color & 0x00FFFFFF) != 0)
		{
			if (p.sprite_type == '2')
				s.alpha = SPRITE_2_TRANSPARENCY;
			else if (p.sprite_type == '3')
				s.alpha = SPRITE_3_TRANSPARENCY;
			if (s.alpha < 1.0)
				pixel_put_blend(&data->img, (t_pixel){p.stripe,
					s.y, s.color, s.alpha});
			else
				put_pixel(&data->img, p.stripe, s.y, s.color);
		}
		s.y++;
	}
}

static void	render_sprite_column(t_data *data, t_img *texture, t_sprite_pxl p)
{
	int	tex_x;

	tex_x = (int)(256 * (p.stripe - p.draw_params[2])
			* texture->width / p.draw_params[1]) / 256;
	p.draw_params[7] = tex_x;
	if (p.draw_params[5] > 0 && p.stripe >= 0 && p.stripe < WIN_WIDTH
		&& p.draw_params[5] < data->z_buffer[p.stripe])
		render_sprite_pixels(data, texture, p);
}
