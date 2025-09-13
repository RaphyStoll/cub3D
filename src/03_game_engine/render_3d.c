/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:32:00 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 10:28:35 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	render_3d(t_data *data)
{
	if (data->keys.j || fps_locker())
	{
		clear_image(data);
		if (data->death.state == GAME_OVER)
			return (print_game_over(data), true);
		if (!set(&data->ray, init_ray(data)))
			return (false);
		move_player(data);
		gameplay_events(data);
		draw_floor_and_ceiling(data);
		render_walls_mt(data);
		enemy_ai_update_all(data);
		draw_all_entities(data);
		death(data);
		apply_blur(data);
		draw_minimap(data);
		aa_switch(data);
		draw_fps_counter(data);
		safe_free((void **)&data->ray);
	}
	return (true);
}

static void	print_ray(t_ray *ray, const int l_h, const int d_s, const int d_e)
{
	return ;
	printf("Center ray: "
		"dist=%.2f, height=%d, start=%d, end=%d, hit_pos=(%d,%d)\n",
		ray->perp_wall_dist, l_h, d_s, d_e, ray->map_x, ray->map_y);
}

void render_column(t_data *data, t_ray *ray, int x)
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

static void	clear_image(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->img.height)
	{
		x = 0;
		while (x < data->img.width)
		{
			put_pixel(&data->img, x, y, 0x000000);
			x++;
		}
		y++;
	}
}

static void	calculate_fps(t_data *data)
{
	unsigned long	current_time;
	unsigned long	frame_time;

	current_time = get_time_in_ms();
	if (data->last_frame_time == 0)
		data->last_frame_time = current_time;
	frame_time = current_time - data->last_frame_time;
	if (frame_time > 0)
		data->fps = 1000.0 / frame_time;
	else
		data->fps = 0.0;
	data->last_frame_time = current_time;
}

static void	draw_fps_counter(t_data *data)
{
	char	fps_str[50];
	char	blur_info[100];
	char	minimap_info[50];
	char	sprint_info[50];
	char	aa_info[50];
	char	aa_intenisty[50];
	char	mt[50];
	char	fps_lock[50];
	int		pos;

	pos = 1;
	calculate_fps(data);
	sprintf(fps_str, "FPS: %.1f", data->fps);
	sprintf(mt, "Multi-threads : %s (K key)", data->keys.k ? "OFF" : "ON");
	sprintf(fps_lock, "FPS locking : %s (J key)", data->keys.j ? "OFF" : "ON");
	sprintf(blur_info, "Blur: R=%.2f G=%.2f [7/8=grad, 9/0=radius]", data->blur_radius, data->blur_gradient);
	sprintf(minimap_info, "Minimap: %s", data->minimap_enabled ? "ON" : "OFF");
	sprintf(sprint_info, "Sprint: %s", data->keys.shift ? "ON" : "OFF");
	sprintf(aa_info, "Anti-alaising :  %s (J key)", data->aa.config.enabled ? "ON" : "OFF");
	sprintf(aa_intenisty, "intensity : %d (L key)", data->aa.config.intensity);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FF00, fps_str);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FFFF, mt);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FFFF, fps_lock);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FFFF, blur_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFFFF00, minimap_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF0000, sprint_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF8000, aa_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF8000, aa_intenisty);
}
