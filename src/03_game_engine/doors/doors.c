#define DOOR_TRANSPARENT_COLOR 0xFF00FF
#include "../includes/cub3d.h"
#include "../includes/platform.h"
#include <math.h>
#include <stdio.h>
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 19:12:22 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 19:12:22 by blucken          ###   ########.ch       */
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
    double wall_x;
    int tex_x, tex_y, y, color;
    t_img *texture = &data->door_texture;

    printf_debug("ENTER DRAW DOOR x=%d map_x=%d map_y=%d\n", x, ray->map_x, ray->map_y);
    
    // Vérification de la texture
    if (!texture || !texture->img)
    {
        printf_debug("draw_door: texture not loaded or invalid\n");
        return;
    }
    
    // Calcul de wall_x
    if (ray->side == 0)
        wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
    else
        wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
    wall_x -= floor(wall_x);
    
    // Recherche de l'index de la porte
    for (int i = 0; i < data->door_count; i++)
    {
        if (data->doors[i].x == ray->map_x && data->doors[i].y == ray->map_y)
        {
            door_index = i;
            break;
        }
    }
    
    if (door_index < 0)
    {
        printf_debug("draw_door: no door found at map_x=%d map_y=%d\n", ray->map_x, ray->map_y);
        return;
    }
    
    printf_debug("draw_door: found door %d at (%d,%d) open_percentage=%.2f\n", 
                 door_index, ray->map_x, ray->map_y, data->doors[door_index].open_percentage);
    
    // Calcul simple de tex_x
    tex_x = (int)(wall_x * texture->width) % texture->width;
    if (tex_x < 0) tex_x = 0;
    if (tex_x >= texture->width) tex_x = texture->width - 1;
    
    printf_debug("draw_door: wall_x=%.2f tex_x=%d texture_width=%d\n", wall_x, tex_x, texture->width);
    printf_debug("draw_door: drawing from y=%d to y=%d\n", ray->draw_start, ray->draw_end);
    
    y = ray->draw_start;
    while (y < ray->draw_end)
    {
        tex_y = (int)((y - WIN_HEIGHT / 2 + ray->line_height / 2) * texture->height / ray->line_height);
        if (tex_y < 0) tex_y = 0;
        if (tex_y >= texture->height) tex_y = texture->height - 1;
        
        color = *(unsigned int*)(texture->addr + (tex_y * texture->line_length + tex_x * (texture->bits_per_pixel / 8)));
        if ((color & 0x00FFFFFF) != 0)
        {
            my_mlx_pixel_put(&data->img, x, y, color);
        }
        y++;
    }
    
    printf_debug("draw_door: finished drawing door\n");
}

