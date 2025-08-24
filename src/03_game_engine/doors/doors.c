#include "../includes/cub3d.h"
#include "../includes/platform.h"
#include <math.h>
#include <stdio.h>
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:11:12 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 14:11:28 by blucken          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

int	is_adjacent_to_door(t_data *data, int *door_index)
{
	int	i;
	int	player_x;
	int	player_y;

	player_x = (int)data->player.pos_x;
	player_y = (int)data->player.pos_y;
	for (i = 0; i < data->door_count; i++)
	{
		if ((abs(player_x - data->doors[i].x) <= 1) && \
			(abs(player_y - data->doors[i].y) <= 1))
		{
			*door_index = i;
			return (1);
		}
	}
	return (0);
}

void draw_door(t_data *data, t_ray *ray, int x)
{
    int door_index = -1;
    double wall_x, offset = 0.0, shadingFactor = 1.0;
    int tex_x, tex_y, y, color;
    t_img *texture = &data->door_texture;

    if (!texture || !texture->img)
        return;
    if (ray->side == 0)
        wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
    else
        wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
    wall_x -= floor(wall_x);
    for (int i = 0; i < data->door_count; i++)
        if (data->doors[i].x == ray->map_x && data->doors[i].y == ray->map_y)
            door_index = i;
    if (door_index < 0)
        return;
    double open_percentage = data->doors[door_index].open_percentage;
    if (open_percentage >= 0.99)
        return;
    if (data->doors[door_index].door_type == DOOR_TYPE_SLIDING)
    {
        offset = ray->door_open_offset;
        if (wall_x > open_percentage && wall_x < 1.0)
            return;
        tex_x = (int)((wall_x + offset) * texture->width) % texture->width;
    }
    else if (data->doors[door_index].door_type == DOOR_TYPE_DOUBLE_HINGED)
    {
        double player_side = data->doors[door_index].player_side;
        int left_panel = (wall_x < 0.5);
        double max_open_angle = M_PI / 2.0;
        double current_angle = open_percentage * max_open_angle;
        double normalized_x = left_panel ? (wall_x * 2.0) : ((wall_x - 0.5) * 2.0);
        double distance_from_anchor = left_panel ? (0.5 - wall_x) : (wall_x - 0.5);
        if ((left_panel && player_side > 0 && distance_from_anchor < open_percentage * 0.5) ||
            (!left_panel && player_side < 0 && distance_from_anchor < open_percentage * 0.5))
            return;
        double rotated_x = left_panel ?
            (player_side > 0 ? normalized_x * (1.0 - open_percentage) : normalized_x * cos(current_angle)) :
            (player_side < 0 ? normalized_x * (1.0 - open_percentage) : normalized_x * cos(current_angle));
        tex_x = left_panel ?
            (int)(rotated_x * texture->width / 2) % texture->width :
            (int)((rotated_x * texture->width / 2) + texture->width / 2) % texture->width;
        shadingFactor = 1.0;
        if (open_percentage > 0.0)
        {
            double pivot_distance = left_panel ? normalized_x : (1.0 - normalized_x);
            shadingFactor = 1.0 - (open_percentage * 0.5 * (1.0 - pivot_distance));
        }
        tex_x = (tex_x < 0) ? 0 : tex_x;
        tex_x = (tex_x >= texture->width) ? texture->width - 1 : tex_x;
    }
    else
        tex_x = (int)((wall_x + ray->door_open_offset) * texture->width) % texture->width;

    y = ray->draw_start;
    while (y < ray->draw_end)
    {
        tex_y = (int)((y - WIN_HEIGHT / 2 + ray->line_height / 2) * texture->height / ray->line_height);
        color = *(unsigned int*)(texture->addr + (tex_y * texture->line_length + tex_x * (texture->bits_per_pixel / 8)));
        if (door_index >= 0)
        {
            int r = ((color >> 16) & 0xFF) * shadingFactor;
            int g = ((color >> 8) & 0xFF) * shadingFactor;
            int b = (color & 0xFF) * shadingFactor;
            color = (r << 16) | (g << 8) | b;
        }
        if ((color & 0x00FFFFFF) != 0)
            my_mlx_pixel_put(&data->img, x, y, color);
        y++;
    }
}
