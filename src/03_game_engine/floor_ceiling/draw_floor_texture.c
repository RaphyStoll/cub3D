/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_texture.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 21:01:38 by blucken           #+#    #+#             */
/*   Updated: 2025/11/26 18:25:12 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static void	set_params(t_data *data, t_cf_draw *f);
static void	draw_floor_scanline(t_data *data, t_cf_draw *f, t_img *texture);

void	draw_floor_texture(t_data *data)
{
	t_cf_draw	f;
	t_img		*texture;

	texture = &data->textures.floor;
	f.y = WIN_HEIGHT / 2;
	while (f.y < WIN_HEIGHT)
	{
		set_params(data, &f);
		draw_floor_scanline(data, &f, texture);
		f.y++;
	}
}

static void	draw_floor_scanline(t_data *data, t_cf_draw *f, t_img *texture)
{
	int	pixel_offset;

	f->x = 0;
	while (f->x < WIN_WIDTH)
	{
		f->tex_x = (int)(texture->width
				* (f->floor_x - floor(f->floor_x)));
		f->tex_y = (int)(texture->height
				* (f->floor_y - floor(f->floor_y)));
		if (f->tex_x < 0)
			f->tex_x += texture->width;
		else if (f->tex_x >= texture->width)
			f->tex_x %= texture->width;
		if (f->tex_y < 0)
			f->tex_y += texture->height;
		else if (f->tex_y >= texture->height)
			f->tex_y %= texture->height;
		pixel_offset = f->tex_y * texture->line_length;
		pixel_offset += f->tex_x * (texture->bits_per_pixel / 8);
		f->color = *(unsigned int *)(texture->addr + pixel_offset);
		put_pixel(&data->img, f->x, f->y, f->color);
		f->floor_x += f->floor_step_x;
		f->floor_y += f->floor_step_y;
		f->x++;
	}
}

static void	set_params(t_data *data, t_cf_draw *f)
{
	f->ray_dir_x0 = data->player.dir_x
		- data->player.plane_x;
	f->ray_dir_y0 = data->player.dir_y
		- data->player.plane_y;
	f->ray_dir_x1 = data->player.dir_x + data->player.plane_x;
	f->ray_dir_y1 = data->player.dir_y + data->player.plane_y;
	f->p = f->y - WIN_HEIGHT / 2 + data->aa.jitter_y;
	f->pos_z = 0.5 * WIN_HEIGHT;
	f->row_distance = f->pos_z / f->p;
	f->floor_step_x = f->row_distance
		* (f->ray_dir_x1 - f->ray_dir_x0) / WIN_WIDTH;
	f->floor_step_y = f->row_distance
		* (f->ray_dir_y1 - f->ray_dir_y0) / WIN_WIDTH;
	f->floor_x = data->player.pos_x + f->row_distance * f->ray_dir_x0;
	f->floor_y = data->player.pos_y + f->row_distance * f->ray_dir_y0;
	f->x = 0;
}
