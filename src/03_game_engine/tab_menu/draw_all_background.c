/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_all_background.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 14:14:15 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/26 14:46:55 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_back_shortcuts(t_data *data);
static void	draw_back_config(t_data *data);
static void	draw_back_config_shady(t_data *data);
static void	draw_back_shortcuts_shady(t_data *data);

void	draw_all_background(t_data *data)
{
	draw_back_config_shady(data);
	draw_back_config(data);
	draw_back_shortcuts_shady(data);
	draw_back_shortcuts(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
}

static void	draw_back_config_shady(t_data *data)
{
	int		color;
	double	alpha;
	int		i;
	int		j;

	color = 0x000000;
	alpha = 0.35;
	i = START_POINT_CONFIG_X - 5;
	while (i < (END_POINT_CONFIG_X + 5))
	{
		j = START_POINT_CONFIG_Y - 5;
		while (j < (END_POINT_CONFIG_Y + 5))
		{
			pixel_put_blend(&data->img, (t_pixel){
				i,
				j,
				color,
				alpha
			});
			j++;
		}
		i++;
	}
}

static void	draw_back_shortcuts_shady(t_data *data)
{
	int		color;
	double	alpha;
	int		i;
	int		j;

	color = 0x000000;
	alpha = 0.35;
	i = START_POINT_SHORTCUTS_X - 5;
	while (i < (END_POINT_SHORTCUTS_X + 5))
	{
		j = START_POINT_SHORTCUTS_Y - 5;
		while (j < (END_POINT_SHORTCUTS_Y + 5))
		{
			pixel_put_blend(&data->img, (t_pixel){
				i,
				j,
				color,
				alpha
			});
			j++;
		}
		i++;
	}
}

static void	draw_back_config(t_data *data)
{
	int		color;
	double	alpha;
	int		i;
	int		j;

	color = 0x404040;
	alpha = 0.35;
	i = START_POINT_CONFIG_X;
	while (i < END_POINT_CONFIG_X)
	{
		j = START_POINT_CONFIG_Y;
		while (j < END_POINT_CONFIG_Y)
		{
			pixel_put_blend(&data->img, (t_pixel){
				i,
				j,
				color,
				alpha
			});
			j++;
		}
		i++;
	}
}

static void	draw_back_shortcuts(t_data *data)
{
	int		color;
	double	alpha;
	int		i;
	int		j;

	color = 0x404040;
	alpha = 0.35;
	i = START_POINT_SHORTCUTS_X;
	while (i < END_POINT_SHORTCUTS_X)
	{
		j = START_POINT_SHORTCUTS_Y;
		while (j < END_POINT_SHORTCUTS_Y)
		{
			pixel_put_blend(&data->img, (t_pixel){
				i,
				j,
				color,
				alpha
			});
			j++;
		}
		i++;
	}
}
