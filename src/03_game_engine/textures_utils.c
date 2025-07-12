/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:51:53 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 20:24:31 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "types.h"
#include "cub3d.h"

static t_img	*get_wall_texture(t_data *data, t_ray *ray);
static double	calculate_wall_x(t_data *data, t_ray *ray);
static int		calculate_tex_x(t_img *tex, double wall_x);
static int		calculate_tex_y(t_img *tex, int y, int line_height,
					int screen_height);

int	select_wall_color(t_data *data, t_ray *ray, int y, int line_height)
{
	t_img	*tex;
	int		tex_x;
	int		tex_y;
	char	*pixel_ptr;
	int		color;

	tex = get_wall_texture(data, ray);
	tex_x = calculate_tex_x(tex, calculate_wall_x(data, ray));
	tex_y = calculate_tex_y(tex, y, line_height, data->img.height);
	pixel_ptr = tex->addr
		+ (tex_y * tex->line_length)
		+ (tex_x * (tex->bits_per_pixel / 8));
	color = *(unsigned int *)pixel_ptr;
	return (shade_color(color, ray->side));
}

static t_img	*get_wall_texture(t_data *data, t_ray *ray)
{
	t_img	*tex;

	if (ray->side == 0)
	{
		if (ray->ray_dir_x < 0)
			tex = &data->textures.west;
		else
			tex = &data->textures.east;
	}
	else
	{
		if (ray->ray_dir_y < 0)
			tex = &data->textures.north;
		else
			tex = &data->textures.south;
	}
	return (tex);
}

static double	calculate_wall_x(t_data *data, t_ray *ray)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	return (wall_x - floor(wall_x));
}

static int	calculate_tex_x(t_img *tex, double wall_x)
{
	int	tex_x;

	tex_x = (int)(wall_x * (double)tex->width);
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= tex->width)
		tex_x = tex->width - 1;
	return (tex_x);
}

static int	calculate_tex_y(t_img *tex, int y,
		int line_height, int screen_height)
{
	int	tex_y;

	tex_y = (int)(((double)(y - (screen_height - line_height) / 2)
				/ (double)line_height) * tex->height);
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= tex->height)
		tex_y = tex->height - 1;
	return (tex_y);
}
