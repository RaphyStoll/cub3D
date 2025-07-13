/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_player_marker.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:55:30 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 22:00:40 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	get_triangle_points(t_triangle_params *p, t_triangle *t)
{
	double	perp_x;
	double	perp_y;

	t->a.x = p->center_x + p->triangle_height * sin(p->angle);
	t->a.y = p->center_y - p->triangle_height * cos(p->angle);
	perp_x = cos(p->angle);
	perp_y = sin(p->angle);
	t->b.x = p->center_x - p->triangle_base / 2.0 * perp_x;
	t->b.y = p->center_y + p->triangle_base / 2.0 * perp_y;
	t->c.x = p->center_x + p->triangle_base / 2.0 * perp_x;
	t->c.y = p->center_y - p->triangle_base / 2.0 * perp_y;
}

static int	point_in_triangle(int x, int y, t_triangle *t)
{
	double	denom;
	double	w1;
	double	w2;
	double	w3;

	denom = ((t->b.y - t->c.y) * (t->a.x - t->c.x)
			+ (t->c.x - t->b.x) * (t->a.y - t->c.y));
	if (denom == 0)
		return (0);
	w1 = ((t->b.y - t->c.y) * (x - t->c.x)
			+ (t->c.x - t->b.x) * (y - t->c.y)) / denom;
	w2 = ((t->c.y - t->a.y) * (x - t->c.x)
			+ (t->a.x - t->c.x) * (y - t->c.y)) / denom;
	w3 = 1 - w1 - w2;
	return (w1 >= 0 && w2 >= 0 && w3 >= 0);
}

static void	draw_filled_triangle(t_img *img, t_triangle *t, int color)
{
	t_bounds	b;

	b.min_x = (int)fmin(fmin(t->a.x, t->b.x), t->c.x);
	b.max_x = (int)fmax(fmax(t->a.x, t->b.x), t->c.x);
	b.min_y = (int)fmin(fmin(t->a.y, t->b.y), t->c.y);
	b.max_y = (int)fmax(fmax(t->a.y, t->b.y), t->c.y);
	b.i = b.min_x - 1;
	while (++b.i <= b.max_x)
	{
		b.j = b.min_y - 1;
		while (++b.j <= b.max_y)
		{
			if (point_in_triangle(b.i, b.j, t))
				my_mlx_pixel_put(img, b.i, b.j, color);
		}
	}
}

void	draw_player_marker(t_data *data)
{
	t_triangle_params	p;
	t_triangle			t;

	p.center_x = MINIMAP_SIZE / 2;
	p.center_y = MINIMAP_SIZE / 2;
	p.triangle_height = MINIMAP_SIZE / 20;
	p.triangle_base = MINIMAP_SIZE / 25;
	p.angle = 0;
	get_triangle_points(&p, &t);
	draw_filled_triangle(&data->minimap_img, &t, PLAYER_COLOR);
}
