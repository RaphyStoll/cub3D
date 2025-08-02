/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:45:18 by blucken           #+#    #+#             */
/*   Updated: 2025/08/02 01:11:50 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	cleanup_sprites(t_data *data);
static void	cleanup_map_grid(t_data *data);
static void	cleanup_map_textures(t_data *data);
static void	cleanup_texture_images(t_data *data);

void	cleanup(t_data *data)
{
	if (data->z_buffer)
		safe_free((void **)&data->z_buffer);
	cleanup_ray(data);
	cleanup_aa(data);
	cleanup_sprites(data);
	cleanup_map_grid(data);
	cleanup_map_textures(data);
	cleanup_texture_images(data);
	cleanup_blur_filter(data);
	game_audio_cleanup(data);
	if (data->img.img)
		mlx_destroy_image(data->mlx, data->img.img);
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		safe_free((void **)&data->mlx);
	}
	printf_debug("Cleanup complete\n");
	if (DEBUG_MODE)
		close_debug_fd();
}

static void	cleanup_sprites(t_data *data)
{
	int	i;

	if (data->sprites)
		safe_free((void **)&data->sprites);
	i = 0;
	while (i < data->sprite_config_count)
	{
		if (data->sprite_configs[i].texture_path)
			safe_free((void **)&data->sprite_configs[i].texture_path);
		i++;
	}
}

static void	cleanup_map_grid(t_data *data)
{
	int	i;

	if (data->map.grid)
	{
		i = 0;
		while (i < data->map.height)
		{
			if (data->map.grid[i])
				safe_free((void **)&data->map.grid[i]);
			i++;
		}
		safe_free((void **)&data->map.grid);
	}
}

static void	cleanup_map_textures(t_data *data)
{
	if (data->map.north_texture)
		safe_free((void **)&data->map.north_texture);
	if (data->map.south_texture)
		safe_free((void **)&data->map.south_texture);
	if (data->map.west_texture)
		safe_free((void **)&data->map.west_texture);
	if (data->map.east_texture)
		safe_free((void **)&data->map.east_texture);
	if (data->map.floor_texture)
		safe_free((void **)&data->map.floor_texture);
	if (data->map.ceiling_texture)
		safe_free((void **)&data->map.ceiling_texture);
	if (data->map.door_texture)
		safe_free((void **)&data->map.door_texture);
}

static void	cleanup_texture_images(t_data *data)
{
	if (data->textures.north.img)
		mlx_destroy_image(data->mlx, data->textures.north.img);
	if (data->textures.south.img)
		mlx_destroy_image(data->mlx, data->textures.south.img);
	if (data->textures.east.img)
		mlx_destroy_image(data->mlx, data->textures.east.img);
	if (data->textures.west.img)
		mlx_destroy_image(data->mlx, data->textures.west.img);
	if (data->textures.floor.img)
		mlx_destroy_image(data->mlx, data->textures.floor.img);
	if (data->textures.ceiling.img)
		mlx_destroy_image(data->mlx, data->textures.ceiling.img);
	if (data->door_texture.img)
		mlx_destroy_image(data->mlx, data->door_texture.img);
}
