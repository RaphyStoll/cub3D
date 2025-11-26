/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_shortcut.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 15:28:12 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/26 14:58:47 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define X 0
#define Y 50

static void	up_y(int *y);
static void	draw_global_info(t_data *data, int *x, int *y);
static void	draw_all_config_keys(t_data *data, int *x, int *y);
static void	draw_debug_keys(t_data *data, int *x, int *y);

void	draw_shortcut(t_data *data)
{

	int		x;
	int		y;
	char	info[100];

	x = 25;
	y = 250;
	draw_global_info(data, &x, &y);
	sprintf(info, "List of the all shortcuts :");
	up_y(&y);
	mlx_string_put(data->mlx, data->win, x, y - 8, 0xFFFFFF, info);
	up_y(&y);
	draw_all_config_keys(data, &x, &y);
	draw_debug_keys(data, &x, &y);
}

static void	draw_global_info(t_data *data, int *x, int *y)
{
	char	sound_info[100];

	if (data->sounds.sound_enable)
		sprintf(sound_info, "Sound : ENABLED");
	else
		sprintf(sound_info,
			"Sound : DISABLED -> looking log for enable instructions");
	mlx_string_put(data->mlx, data->win, *x, *y, 0xFFFFFF, sound_info);
	up_y(y);
}

static void	draw_all_config_keys(t_data *data, int *x, int *y)
{
	char	minimap[100];
	char	opendoors[100];

	sprintf(minimap, "M = toggle on/off Minimap");
	mlx_string_put(data->mlx, data->win, *x, *y, 0xFFFFFF, minimap);
	up_y(y);
	sprintf(opendoors, "E = Open/Close doors");
	mlx_string_put(data->mlx, data->win, *x, *y, 0xFFFFFF, opendoors);
	up_y(y);
}

static void	draw_debug_keys(t_data *data, int *x, int *y)
{
	char	isdead[100];
	char	fast_exit[100];

	if (DEBUG_MODE == 1)
	{
		sprintf(isdead, "[debug] N = just die");
		mlx_string_put(data->mlx, data->win, *x, *y, 0xFFFFFF, isdead);
		up_y(y);
		sprintf(fast_exit, "[debug] B = fast exit");
		mlx_string_put(data->mlx, data->win, *x, *y, 0xFFFFFF, fast_exit);
		up_y(y);
	}
	else
	{
		(void)data;
		(void)x;
		(void)y;
	}
}

static void	up_y(int *y)
{
	*y += 20;
}
