/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:31:40 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:31:46 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "types.h"
#include "cub3d.h"

static int	get_reflection_wall_color(t_ray *ray, int y);
static int	get_reflection_texture_color(t_data *data, t_ray *ray,
				int y, int line_height);
static int	get_metal_wall_color(int y, int side);
static int	get_texture_wall_color(t_data *data,
				t_ray *ray, int y, int line_height);

int	select_wall_color(t_data *data, t_ray *ray, int y, int line_height)
{
	if (ray->reflection_count > 0)
	{
		if (ray->final_wall_type == 'M')
			return (get_reflection_wall_color(ray, y));
		else
			return (get_reflection_texture_color(data, ray, y, line_height));
	}
	if (ray->hit_type == 'M')
		return (get_metal_wall_color(y, ray->side));
	return (get_texture_wall_color(data, ray, y, line_height));
}

static int	get_reflection_wall_color(t_ray *ray, int y)
{
	if (ray->final_wall_type == 'M')
	{
		return (shade_color((0x606060 + ((y % 3) * 8 << 16)
					+ ((y % 3) * 8 << 8) + (y % 3) * 8), ray->side));
	}
	return (-1);
}

static int	get_reflection_texture_color(t_data *data,
					t_ray *ray, int y, int line_height)
{
	t_img	*tex;
	int		tex_x;
	int		tex_y;
	int		color;

	tex = get_wall_texture(data, ray);
	tex_x = calculate_tex_x(tex, calculate_wall_x(data, ray));
	tex_y = calculate_tex_y(tex, y, line_height, data->img.height);
	color = *(unsigned int *)(tex->addr + (tex_y * tex->line_length)
			+ (tex_x * (tex->bits_per_pixel / 8)));
	return (shade_color(((color >> 1) & 0x7F7F7F)
			+ ((color >> 2) & 0x3F3F3F), ray->side));
}

static int	get_metal_wall_color(int y, int side)
{
	int	base_silver;
	int	variation;
	int	color;

	base_silver = 0xA0A0A0;
	variation = (y % 6) * 4;
	color = base_silver + (variation << 16) + (variation << 8) + variation;
	return (shade_color(color, side));
}

static int	get_texture_wall_color(t_data *data,
				t_ray *ray, int y, int line_height)
{
	t_img	*tex;
	int		tex_x;
	int		tex_y;
	char	*pixel_ptr;
	int		color;

	tex = get_wall_texture(data, ray);
	tex_x = calculate_tex_x(tex, calculate_wall_x(data, ray));
	tex_y = calculate_tex_y(tex, y, line_height, data->img.height);
	pixel_ptr = tex->addr + (tex_y * tex->line_length)
		+ (tex_x * (tex->bits_per_pixel / 8));
	color = *(unsigned int *)pixel_ptr;
	return (shade_color(color, ray->side));
}
