/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:32:00 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 10:46:59 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_fps_counter(t_data *data);
static void	clear_image(t_data *data);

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
