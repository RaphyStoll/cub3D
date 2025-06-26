/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_mlx.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:15:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	destroy_mlx_image(t_data *data);
static void	destroy_mlx_window(t_data *data);
static void	destroy_mlx_display(t_data *data);

void	cleanup_mlx(t_data *data)
{
	destroy_mlx_image(data);
	destroy_mlx_window(data);
	destroy_mlx_display(data);
}

static void	destroy_mlx_image(t_data *data)
{
	if (data->img.img)
		mlx_destroy_image(data->mlx, data->img.img);
}

static void	destroy_mlx_window(t_data *data)
{
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
}

static void	destroy_mlx_display(t_data *data)
{
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		free(data->mlx);
	}
}
