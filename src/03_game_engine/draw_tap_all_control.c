/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_tap_all_control.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 15:28:12 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/22 16:15:02 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define X 0
#define Y 50

static void	up_y(int *y);
static void	draw_global_info(t_data *data, int *x, int *y);
static void	draw_all_config_keys(t_data *data, int *x, int *y);
static void	draw_debug_keys(t_data *data, int *x, int *y);

void	draw_tab_all_control(t_data *data, int *pos)
{
	int		x;
	int		y;
	char	info[100];

	x = 25;
	y = 250;
	(void)pos;
	draw_global_info(data, &x, &y);
	sprintf(info, "List of the all shortcuts :");
	up_y(&y);
	draw_text_with_background(data, x, y, info);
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
	draw_text_with_background(data, *x, *y, sound_info);
	up_y(y);
}

static void	draw_all_config_keys(t_data *data, int *x, int *y)
{
	char	minimap[100];
	char	opendoors[100];

	sprintf(minimap, "M = toggle on/off Minimap");
	draw_text_with_background(data, *x, *y, minimap);
	up_y(y);
	sprintf(opendoors, "E = Open/Close doors");
	draw_text_with_background(data, *x, *y, opendoors);
	up_y(y);
}

static void	draw_debug_keys(t_data *data, int *x, int *y)
{
	char	isdead[100];
	char	fast_exit[100];

	if (DEBUG_MODE == 1)
	{
		sprintf(isdead, "[debug] N = just die");
		draw_text_with_background(data, *x, *y, isdead);
		up_y(y);
		sprintf(fast_exit, "[debug] B = fast exit");
		draw_text_with_background(data, *x, *y, fast_exit);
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
