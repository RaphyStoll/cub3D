/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:06:18 by blucken           #+#    #+#             */
/*   Updated: 2025/11/15 15:22:45 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_mlx_context(t_data *data);
static void	init_window(t_data *data);
static void	init_image(t_data *data);
static void	init_z_buffer(t_data *data);

void	init_data(t_data *data)
{
	ft_memset(data, 0, sizeof(t_data));
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	init_mlx_context(data);
	init_window(data);
	init_image(data);
	init_z_buffer(data);
	init_minimap(data);
	load_menu(data);
	data->max_sprites = 100;
	data->sprites = NULL;
	data->max_enemies = 50;
	ft_memset(&data->death, 0, sizeof(t_death));
	data->death.delta_angle = 5;
	data->death.x_osc = -100;
	data->death.state = OSCILLATION;
	data->tab_options_enable = false;
	data->state = MENU;
	data->player_is_dead = false;
	init_aa(data);
	if (DEBUG_MODE)
		data->debug_mode = 1;
	printf_debug("Data initialized successfully\n");
	init_blur_lookup(data);
}

static void	init_mlx_context(t_data *data)
{
	data->mlx = NULL;
	data->mlx = mlx_init();
	if (!data->mlx)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MLX_INIT);
		exit(1);
	}
}

static void	init_window(t_data *data)
{
	data->win = mlx_new_window(data->mlx, WIN_WIDTH, WIN_HEIGHT, "Cub3D");
	if (!data->win)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to create window\n");
		mlx_destroy_display(data->mlx);
		safe_free((void **)&data->mlx);
		exit(1);
	}
}

static void	init_image(t_data *data)
{
	data->img.img = mlx_new_image(data->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!data->img.img)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MLX_WINDOW);
		mlx_destroy_window(data->mlx, data->win);
		mlx_destroy_display(data->mlx);
		safe_free((void **)&data->mlx);
		exit(1);
	}
	data->img.addr = mlx_get_data_addr(data->img.img, &data->img.bits_per_pixel,
			&data->img.line_length, &data->img.endian);
	data->img.width = WIN_WIDTH;
	data->img.height = WIN_HEIGHT;
}

static void	init_z_buffer(t_data *data)
{
	data->z_buffer = malloc(sizeof(double) * WIN_WIDTH);
	if (!data->z_buffer)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MALLOC);
		mlx_destroy_image(data->mlx, data->img.img);
		mlx_destroy_window(data->mlx, data->win);
		mlx_destroy_display(data->mlx);
		safe_free((void **)&data->mlx);
		exit(1);
	}
}
