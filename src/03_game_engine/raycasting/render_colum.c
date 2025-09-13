/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_colum.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:44:19 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 11:08:26 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	print_ray(t_ray *ray, const int l_h, const int d_s, const int d_e);

void	render_column(t_data *data, t_ray *ray, int x)
{
	int	y;
	int	line_height;
	int	draw_start;
	int	draw_end;
	int	color;

	setup_ray(ray, data, 2 * x / (double)data->img.width - 1);
	perform_dda(ray, data, 0, 0);
	line_height = compute_line_height(compute_perp_dist(ray, &data->player),
			data->img.height);
	compute_draw_limits(line_height, data->img.height, &draw_start, &draw_end);
	if (x == data->img.width / 2 && data->debug_mode == 1)
		print_ray(ray, line_height, draw_start, draw_end);
	ray->line_height = line_height;
	ray->draw_start = draw_start;
	ray->draw_end = draw_end;
	if (ray->hit_type == 'D' || is_door_at(data, ray->map_x, ray->map_y))
		draw_door(data, ray, x);
	else
	{
		y = draw_start;
		while (y <= draw_end)
		{
			color = select_wall_color(data, ray, y, line_height);
			put_pixel(&data->img, x, y, color);
			y++;
		}
	}
	if (ray->first_occluder_dist > 0.0)
		data->z_buffer[x] = ray->first_occluder_dist;
	else
		data->z_buffer[x] = ray->perp_wall_dist;
}

static void	print_ray(t_ray *ray, const int l_h, const int d_s, const int d_e)
{
	return ;
	printf("Center ray: "
		"dist=%.2f, height=%d, start=%d, end=%d, hit_pos=(%d,%d)\n",
		ray->perp_wall_dist, l_h, d_s, d_e, ray->map_x, ray->map_y);
}
