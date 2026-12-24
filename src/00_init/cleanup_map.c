/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_map.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	cleanup_sprites(t_data *data);
static void	cleanup_map_grid(t_data *data);
static void	cleanup_map_textures(t_data *data);
static void	cleanup_texture_images(t_data *data);

/* Frees all that a map brought, and leaves the game ready to load another. */
void	cleanup_map(t_data *data)
{
	cleanup_sprites(data);
	if (data->enemies)
		safe_free((void **)&data->enemies);
	cleanup_map_grid(data);
	if (data->cub_file)
		free_2d_array(&data->cub_file);
	cleanup_map_textures(data);
	cleanup_texture_images(data);
	ft_memset(&data->map, 0, sizeof(t_map));
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->sprite_count = 0;
	data->sprite_config_count = 0;
	data->enemy_count = 0;
	data->door_count = 0;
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
	if (data->map.enemy_texture)
		safe_free((void **)&data->map.enemy_texture);
}

static void	cleanup_texture_images(t_data *data)
{
	t_img *const	images = (t_img *)&data->textures;
	const int		count = sizeof(t_textures) / sizeof(t_img);
	int				i;

	i = -1;
	while (++i < count)
	{
		if (images[i].img)
			mlx_destroy_image(data->mlx, images[i].img);
	}
	if (data->door_texture.img)
		mlx_destroy_image(data->mlx, data->door_texture.img);
	ft_memset(&data->textures, 0, sizeof(t_textures));
	ft_memset(&data->door_texture, 0, sizeof(t_img));
}
