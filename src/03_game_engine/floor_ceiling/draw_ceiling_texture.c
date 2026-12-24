/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ceiling_texture.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 21:01:53 by blucken           #+#    #+#             */
/*   Updated: 2025/11/26 18:12:10 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static void	set_params(t_data *data, t_cf_draw *c);
static void	draw_ceiling_scanline(t_data *data, t_cf_draw *c, t_img *texture);

void	draw_ceiling_texture(t_data *data)
{
	t_img		*texture;
	t_cf_draw	c;

	texture = &data->textures.ceiling;
	c.y = 0;
	while (c.y < WIN_HEIGHT / 2)
	{
		set_params(data, &c);
		draw_ceiling_scanline(data, &c, texture);
		c.y++;
	}
}

static void	draw_ceiling_scanline(t_data *data, t_cf_draw *c, t_img *texture)
{
	int	pixel_offset;

	c->x = 0;
	while (c->x < WIN_WIDTH)
	{
		c->tex_x = (int)(texture->width * (c->floor_x - floor(c->floor_x)));
		c->tex_y = (int)(texture->height * (c->floor_y - floor(c->floor_y)));
		if (c->tex_x < 0)
			c->tex_x += texture->width;
		else if (c->tex_x >= texture->width)
			c->tex_x %= texture->width;
		if (c->tex_y < 0)
			c->tex_y += texture->height;
		else if (c->tex_y >= texture->height)
			c->tex_y %= texture->height;
		pixel_offset = c->tex_y * texture->line_length;
		pixel_offset += c->tex_x * (texture->bits_per_pixel / 8);
		c->color = *(unsigned int *)(texture->addr + pixel_offset);
		put_pixel(&data->img, c->x, c->y, c->color);
		c->floor_x += c->floor_step_x;
		c->floor_y += c->floor_step_y;
		c->x++;
	}
}

static void	set_params(t_data *data, t_cf_draw *c)
{
	c->ray_dir_x0 = -data->player.dir_x + data->player.plane_x;
	c->ray_dir_y0 = -data->player.dir_y + data->player.plane_y;
	c->ray_dir_x1 = -data->player.dir_x - data->player.plane_x;
	c->ray_dir_y1 = -data->player.dir_y - data->player.plane_y;
	c->p = c->y - WIN_HEIGHT / 2 + data->aa.jitter_y;
	c->pos_z = 0.5 * WIN_HEIGHT;
	c->row_distance = c->pos_z / c->p;
	c->floor_step_x = c->row_distance
		* (c->ray_dir_x1 - c->ray_dir_x0) / WIN_WIDTH;
	c->floor_step_y = c->row_distance
		* (c->ray_dir_y1 - c->ray_dir_y0) / WIN_WIDTH;
	c->floor_x = data->player.pos_x + c->row_distance * c->ray_dir_x0;
	c->floor_y = data->player.pos_y + c->row_distance * c->ray_dir_y0;
}
