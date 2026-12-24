/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_colum.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:44:19 by blucken           #+#    #+#             */
/*   Updated: 2025/10/29 16:08:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	shift_draw_limits(t_data *data, t_ray *ray);

void	render_column(t_data *data, t_ray *ray, int x)
{
	int	y;
	int	color;

	setup_ray(ray, data, 2 * x / (double)data->img.width - 1);
	perform_dda(ray, data, 0, 0);
	ray->line_height = compute_line_height(compute_perp_dist(ray,
				&data->player), data->img.height);
	compute_draw_limits(ray->line_height, data->img.height, &ray->draw_start,
		&ray->draw_end);
	shift_draw_limits(data, ray);
	if (ray->hit_type == 'D' || is_door_at(data, ray->map_x, ray->map_y))
		draw_door(data, ray, x);
	else
	{
		y = ray->draw_start;
		while (y <= ray->draw_end)
		{
			color = select_wall_color(data, ray, y, ray->line_height);
			put_pixel(&data->img, x, y, color);
			y++;
		}
	}
	if (ray->first_occluder_dist > 0.0)
		data->z_buffer[x] = ray->first_occluder_dist;
	else
		data->z_buffer[x] = ray->perp_wall_dist;
}

// une passe d'antialiasing lit le mur entre deux lignes de pixels
static void	shift_draw_limits(t_data *data, t_ray *ray)
{
	const double	middle = data->img.height / 2 - data->aa.jitter_y;
	double			half;

	if (data->aa.jitter_y == 0 || ray->perp_wall_dist <= 0.0)
		return ;
	half = data->img.height / ray->perp_wall_dist / 2;
	ray->draw_start = fmax(0, ceil(middle - half));
	ray->draw_end = fmin(data->img.height, ceil(middle + half)) - 1;
}
