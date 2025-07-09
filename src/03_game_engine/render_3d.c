#include "../../libs/winlib/window.h"
#include "../../libs/player_move/player_move.h"
#include "../../includes/types.h"
#include "../../includes/keycodes.h"
#include "../../includes/types.h"
#include "cub3d.h"
#include "libft.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static void render_column(t_data *data, t_ray *ray, int x)
{
    int     y;
    int     line_height;
    int     draw_start; 
    int     draw_end;
    int     color;

    setup_ray(ray, data, 2 * x / (double)data->img.width - 1);
    perform_dda(ray, data->map.grid);
    line_height = compute_line_height(compute_perp_dist(ray), data->img.height);
    compute_draw_limits(line_height, data->img.height, &draw_start, &draw_end);
    color = select_wall_color(ray);
    y = draw_start;
    while (y <= draw_end)
    {
        mlx_pixel_put(data->mlx, data->win, x, y, color);
        y++;
    }
    data->z_buffer[x] = compute_perp_dist(ray);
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
			mlx_pixel_put(data->mlx, data->win, x, y, 0x000000);
			x++;
		}
		y++;
	}
}

static t_ray *init_ray(t_data *data)
{
	t_ray *ray;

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
	t_ray  *ray;

	ray = init_ray(data);
	if (!ray)
		return (false);
	clear_image(data);
	x = 0;
	while (x < data->img.width)
	{
		render_column(data, ray, x);
		x++;
	}
	mlx_put_image_to_window(data->mlx, data->win,
		data->img.img, 0, 0);
	return (true);
}
