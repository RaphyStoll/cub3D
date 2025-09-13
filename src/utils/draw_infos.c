/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_infos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 17:01:48 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 15:51:02 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_fps_counter(t_data *data)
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
	if (data->aa.stats.current_algo == FXAA)
		sprintf(aa_type, "aa type : FXAA");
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
