/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 12:49:34 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 12:49:42 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
/**
 * @brief init all structs
 * 
 * @param data will be allocated in init
 */
void	init_data(t_data *data)
{
	ft_memset(data, 0, sizeof(t_data));
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->mlx = mlx_init();
	if (!data->mlx)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MLX_INIT);
		exit(1);
	}
	data->win = mlx_new_window(data->mlx, WIN_WIDTH, WIN_HEIGHT, "Cub3D");
	if (!data->win)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to create window\n");
		mlx_destroy_display(data->mlx);
		free(data->mlx);
		exit(1);
	}
	data->img.img = mlx_new_image(data->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!data->img.img)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MLX_WINDOW);
		mlx_destroy_window(data->mlx, data->win);
		mlx_destroy_display(data->mlx);
		free(data->mlx);
		exit(1);
	}
	data->img.addr = mlx_get_data_addr(data->img.img, &data->img.bits_per_pixel,
		&data->img.line_length, &data->img.endian);
	data->img.width = WIN_WIDTH;
	data->img.height = WIN_HEIGHT;
	data->player.movespeed = MOVE_SPEED;
	data->player.rotspeed = ROT_SPEED;
	data->z_buffer = malloc(sizeof(double) * WIN_WIDTH);
	if (!data->z_buffer)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MALLOC);
		mlx_destroy_image(data->mlx, data->img.img);
		mlx_destroy_window(data->mlx, data->win);
		mlx_destroy_display(data->mlx);
		free(data->mlx);
		exit(1);
	}
	if (DEBUG_MODE)
		data->debug_mode = 1;
	data->max_sprites = 100;
	data->sprite_count = 0;
	data->sprite_config_count = 0;
	data->sprites = safe_malloc(sizeof(t_sprite) * data->max_sprites, data);
	if (!data->sprites)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MALLOC);
		cleanup(data);
		exit(1);
	}
	printf_debug("Data initialized successfully\n");
}

void	cleanup(t_data *data)
{
	int i;
	if (data->z_buffer)
		free(data->z_buffer);
	if (data->sprites)
		free(data->sprites);
	for (i = 0; i < data->sprite_config_count; i++)
	{
		if (data->sprite_configs[i].texture_path)
			free(data->sprite_configs[i].texture_path);
	}
	if (data->map.grid)
	{
		for (i = 0; i < data->map.height; i++)
			if (data->map.grid[i])
				free(data->map.grid[i]);
		free(data->map.grid);
	}
	if (data->map.north_texture)
		free(data->map.north_texture);
	if (data->map.south_texture)
		free(data->map.south_texture);
	if (data->map.west_texture)
		free(data->map.west_texture);
	if (data->map.east_texture)
		free(data->map.east_texture);
	if (data->map.floor_texture)
		free(data->map.floor_texture);
	if (data->map.ceiling_texture)
		free(data->map.ceiling_texture);
	if (data->map.door_texture)
		free(data->map.door_texture);
	if (data->img.img)
		mlx_destroy_image(data->mlx, data->img.img);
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
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		free(data->mlx);
	}
	printf_debug("Cleanup complete\n");
	if (DEBUG_MODE)
	{
		close_debug_fd();
	}
}

void	init_doors(t_data *data)
{
	int	i;

	data->door_count = 0;
	for (i = 0; i < MAX_DOORS; i++)
	{
		data->doors[i].x = 0;
		data->doors[i].y = 0;
	}
}
