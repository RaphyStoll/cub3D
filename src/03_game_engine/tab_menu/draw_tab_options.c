/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_tab_options.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 11:24:19 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/26 14:38:56 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_aa_info(t_data *data, int *pos);
static void	draw_option(t_data *data, int *pos);
static void	draw_fps(t_data *data, int *pos);

void	draw_tab_options(t_data *data)
{
	int		pos;

	if (data->tab_options_enable == false)
		return ;
	pos = 2;
	draw_all_background(data);
	draw_fps(data, &pos);
	draw_option(data, &pos);
	draw_aa_info(data, &pos);
	draw_shortcut(data);
}

static void	draw_fps(t_data *data, int *pos)
{
	char	fps_str[50];
	char	fps_lock[50];

	sprintf(fps_str, "FPS: %.1f", data->fps);
	if (!data->keys.j)
		sprintf(fps_lock, "FPS locking : ON (J key)");
	else
		sprintf(fps_lock, "FPS locking : OFF (J key)");
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0x00FF00, fps_str);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0x00FF00, fps_lock);
}

static void	draw_aa_info(t_data *data, int *pos)
{
	char	aa_info[50];
	char	aa[80];

	if (!data->aa.config.enabled)
		sprintf(aa_info, "Anti-alaising :  OFF (K key)");
	else
		sprintf(aa_info, "Anti-alaising : ON (K key)");
	sprintf(aa, "%s (L key), %lu ms, step %d (I key)", aa_name(data),
		data->aa.stats.frame_time_us / 1000, data->aa.config.intensity);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0xFF8000, aa_info);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0xFF8000, aa);
}

static void	draw_option(t_data *data, int *pos)
{
	char	minimap_info[50];
	char	sprint[50];
	char	mt[50];
	char	blur[100];

	if (!data->minimap_enabled)
		sprintf(minimap_info, "Minimap: OFF (M key)");
	else
		sprintf(minimap_info, "Minimap: ON (M key)");
	if (!data->keys.shift)
		sprintf(sprint, "Sprint: OFF (Shift Key)");
	else
		sprintf(sprint, "Sprint: ON (Shift Key)");
	if (!data->is_mt)
		sprintf(mt, "Multi-threads : ON (H key)");
	else
		sprintf(mt, "Multi-threads : OFF (H key)");
	sprintf(blur, "Blur: R=%.2f G=%.2f [7/8=grad, 9/0=radius]",
		data->blur_radius, data->blur_gradient);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0xFFFF00, mt);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++,
		0xFFFF00, minimap_info);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0xFFFF00, sprint);
	mlx_string_put(data->mlx, data->win, 25, 20 * (*pos)++, 0x00FFFF, blur);
}
