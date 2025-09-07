/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:32:00 by blucken           #+#    #+#             */
/*   Updated: 2025/09/07 16:44:50 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "types.h"
#include "keycodes.h"
#include "cub3d.h"
#include "libft.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static void		print_ray(t_ray *ray, const int l_h, const int d_s, const int d_e);
void			render_column(t_data *data, t_ray *ray, int x);
static void		clear_image(t_data *data);
static void		calculate_fps(t_data *data);
static void		draw_fps_counter(t_data *data);

static int	is_door_at(t_data *data, int map_x, int map_y)
{
	int	i;

	i = 0;
	while (i < data->door_count)
	{
		if (data->doors[i].x == map_x && data->doors[i].y == map_y)
			return (1);
		i++;
	}
	return (0);
}
static void	print_xpm(t_data *data, char *xpm_path)
{
	t_img   src;
	int     x;
	int     y;
	int     sx;
	int     sy;
	char    *px;
	int     color;
	int     bpp;
	int     ll;
	int     endian;

	if (!data || !data->mlx || !data->win || !xpm_path)
		return ;
	src.img = mlx_xpm_file_to_image(data->mlx, xpm_path,
			&src.width, &src.height);
	if (!src.img)
		return ;
	src.addr = mlx_get_data_addr(src.img, &src.bits_per_pixel,
			&src.line_length, &src.endian);
	if (!src.addr)
	{
		mlx_destroy_image(data->mlx, src.img);
		return ;
	}
	bpp = src.bits_per_pixel / 8;
	ll = src.line_length;
	endian = src.endian;
	(void)endian;
	y = 0;
	while (y < WIN_HEIGHT)
	{
		sy = (src.height * y) / WIN_HEIGHT;
		x = 0;
		while (x < WIN_WIDTH)
		{
			sx = (src.width * x) / WIN_WIDTH;
			px = src.addr + (sy * ll + sx * bpp);
			color = *(unsigned int *)px;
			put_pixel(&data->img, x, y, color);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
	mlx_destroy_image(data->mlx, src.img);
}

static void	print_game_over(t_data *data)
{
	if (data->keys.enter)
		print_xpm(data, "assets/hospital/youaredead.xpm");
	else
		print_xpm(data, "assets/hospital/youdiegpt.xpm");
}
static bool	fps_locker(void)
{
	static unsigned long	last_frame_time = 0;
	unsigned long			current_time;
	const unsigned long		target_frame_time = 1000 / FPS_MAX;

	current_time = get_time_in_ms();
	if (last_frame_time == 0)
	{
		last_frame_time = current_time;
		return (true);
	}
	if (current_time - last_frame_time < target_frame_time)
		return (false);
	last_frame_time = current_time;
	return (true);
}

static void	random_doors_opening(t_data *data)
{
	int	door_index;
	int	px;
	int	py;
	int	on_same_tile;

	if (!data || data->door_count <= 0)
		return ;
	px = (int)data->player.pos_x;
	py = (int)data->player.pos_y;
	door_index = 0;
	while (door_index < data->door_count)
	{
		on_same_tile = (px == data->doors[door_index].x
				&& py == data->doors[door_index].y);
		if ((data->rand++ % 1000) == 0 && !on_same_tile)
		{
			if (data->doors[door_index].open_percentage < 0.999)
				data->doors[door_index].open_percentage = 1.0;
			else
				data->doors[door_index].open_percentage = 0.0;
		}
		door_index++;
	}
}
static void	setup_random(t_data *data)
{
	data->rand = rand();
}
static void	gameplay_events(t_data *data)
{
	setup_random(data);
	random_doors_opening(data);
}

bool	render_3d(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);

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
	char	aa_type[50];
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
	sprintf(aa_info, "Anti-alaising : %s", data->aa.config.enabled ? "ON" : "OFF");
	sprintf(aa_intenisty, "intensity : %d", data->aa.config.intensity);
	if (data->aa.stats.current_algo == BILINEAR)
		sprintf(aa_type, "aa type : BILINEAR");
	else if (data->aa.stats.current_algo == BILINEAR_OPTIMIZED)
		sprintf(aa_type, "aa type : BILINEAR_OPTIMIZED");
	else if (data->aa.stats.current_algo == TRILINEAR)
		sprintf(aa_type, "aa type : TRILINEAR");
	else if (data->aa.stats.current_algo == FXAA)
		sprintf(aa_type, "aa type : FXAA");
	else if (data->aa.stats.current_algo == FSAA)
		sprintf(aa_type, "aa type : FSAA");
	else if (data->aa.stats.current_algo == MLAA)
		sprintf(aa_type, "aa type : MLAA");
	else if (data->aa.stats.current_algo == SMAA)
		sprintf(aa_type, "aa type : SMAA");
	else if (data->aa.stats.current_algo == MSAA_2X)
		sprintf(aa_type, "aa type : MSAA_2X");
	else if (data->aa.stats.current_algo == TAA)
		sprintf(aa_type, "aa type : TAA");
	else if (data->aa.stats.current_algo == MSAA_4X)
		sprintf(aa_type, "aa type : MSAA_4X");
	else if (data->aa.stats.current_algo == SSAA_2X)
		sprintf(aa_type, "aa type : SSAA_2X");
	else if (data->aa.stats.current_algo == CSAA)
		sprintf(aa_type, "aa type : CSAA");
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FF00, fps_str);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FFFF, mt);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FFFF, fps_lock);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0x00FFFF, blur_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFFFF00, minimap_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF0000, sprint_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF8000, aa_info);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF8000, aa_type);
	mlx_string_put(data->mlx, data->win, 10, 20 * (pos++), 0xFF8000, aa_intenisty);
}
