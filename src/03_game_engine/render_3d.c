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

static void my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
    char *dst;

    dst = img->addr + (y * img->line_length
                       + x * (img->bits_per_pixel / 8));
    *(unsigned int *)dst = color;
}


static void render_column(t_data *data, t_ray *ray, int x)
{
	int     y;
	int     line_height;
	int     draw_start; 
	int     draw_end;

	setup_ray(ray, data, 2 * x / (double)data->img.width - 1);
	perform_dda(ray, &data->map);
	line_height = compute_line_height(compute_perp_dist(ray, &data->player), data->img.height);
	compute_draw_limits(line_height, data->img.height, &draw_start, &draw_end);
	
	// Debug pour le rayon du milieu de l'écran
	if (x == data->img.width / 2 && data->debug_mode)
	{
		printf("Center ray: dist=%.2f, height=%d, start=%d, end=%d, hit_pos=(%d,%d)\n", 
			ray->perp_wall_dist, line_height, draw_start, draw_end, ray->map_x, ray->map_y);
	}
	
	y = draw_start;
	while (y <= draw_end)
	{
		int color = select_wall_color(data, ray, y, line_height);
		my_mlx_pixel_put(&data->img, x, y, color);
		y++;
	}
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
			my_mlx_pixel_put(&data->img, x, y, 0x000000);
			x++;
		}
		y++;
	}
}


static t_ray	*init_ray(t_data *data)
{
	t_ray	*ray;


	(void)data;
	ray = ft_calloc(1, sizeof(t_ray));
	if (!ray)
		return (NULL);
	ray->cam_x_l = -1.0;
	ray->cam_x_q1 = -0.5;
	ray->cam_x_q3 = 0.5;
	return (ray);
}

bool	render_3d(t_data *data)
{
	int     x;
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
