/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:07:37 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 20:22:46 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/winlib/window.h"
#include "../../libs/player_move/player_move.h"
#include "types.h"
#include "keycodes.h"
#include "cub3d.h"
#include "libft.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static void		my_mlx_pixel_put(t_img *img, int x, int y, int color);
static void		render_column(t_data *data, t_ray *ray, int x);
static void		clear_image(t_data *data);
static void		print_ray(t_ray *ray, const int l_h,
					const int d_s, const int d_e);

/**
 * @brief Renders the 3D scene.
 *
 * @param data Pointer to the game data structure.
 * @return true if the rendering was successful, false otherwise.
 */
bool	render_3d(t_data *data)
{
	int		x;
	t_ray	*ray;

	ray = init_ray(data);
	if (!ray)
		return (false);
	clear_image(data);
	x = 0;
	move_player(data);
	while (x < data->img.width)
	{
		render_column(data, ray, x);
		x++;
	}
	mlx_put_image_to_window(data->mlx, data->win,
		data->img.img, 0, 0);
	return (true);
}

static void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

static void	render_column(t_data *data, t_ray *ray, int x)
{
	int	y;
	int	line_height;
	int	draw_start;
	int	draw_end;
	int	color;

	setup_ray(ray, data, 2 * x / (double)data->img.width - 1);
	perform_dda(ray, &data->map);
	line_height = compute_line_height(compute_perp_dist(ray, &data->player),
			data->img.height);
	compute_draw_limits(line_height, data->img.height, &draw_start, &draw_end);
	if (x == data->img.width / 2 && data->debug_mode == 1)
	{
		print_ray(ray, line_height, draw_start, draw_end);
	}
	y = draw_start;
	while (y <= draw_end)
	{
		color = select_wall_color(data, ray, y, line_height);
		my_mlx_pixel_put(&data->img, x, y, color);
		y++;
	}
	data->z_buffer[x] = ray->perp_wall_dist;
}

static void	print_ray(t_ray *ray, const int l_h, const int d_s, const int d_e)
{
	printf("Center ray: "
		"dist=%.2f, height=%d, start=%d, end=%d, hit_pos=(%d,%d)\n",
		ray->perp_wall_dist, l_h, d_s, d_e, ray->map_x, ray->map_y);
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
			my_mlx_pixel_put(&data->img, x, y, 0x000000);
			x++;
		}
		y++;
	}
}
