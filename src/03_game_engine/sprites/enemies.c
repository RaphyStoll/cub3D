/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemies.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:12:26 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:35:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	add_enemy(t_data *data, int x, int y)
{
	if (!data)
	{
		printf_debug("Error: data is NULL in add_enemy\n");
		return (1);
	}
	
	if (data->enemies == NULL)
	{
		printf_debug("Initializing enemies array in add_enemy\n");
		init_enemies(data);
	}
	
	if (data->enemy_count >= data->max_enemies)
	{
		printf_debug("Warning: Maximum number of enemies reached (%d)\n", \
			data->max_enemies);
		return (1);
	}
	
	if (!data->enemies)
	{
		printf_debug("Error: Failed to initialize enemies array\n");
		return (1);
	}
	
	data->enemies[data->enemy_count].pos_x = x + 0.5;
	data->enemies[data->enemy_count].pos_y = y + 0.5;
	data->enemies[data->enemy_count].is_active = 1;
	data->enemies[data->enemy_count].scale = ENEMY_TYPE_NORMAL;
	data->enemies[data->enemy_count].z_offset = ENEMY_Z_OFFSET;
	data->enemy_count++;

	printf_debug("Added enemy at (%d, %d), total: %d\n", \
		x, y, data->enemy_count);
	return (0);
}

void	set_enemy_size(t_data *data, int index, double scale, int z_offset)
{
	if (index < 0 || index >= data->enemy_count)
		return ;
	data->enemies[index].scale = scale;
	data->enemies[index].z_offset = z_offset;
}

void	process_ennemy_movement(t_data *data, int i)
{
	return ; // static ennemy
	if ((data->frameid / 100) % 2)
		data->enemies[i].pos_x += 0.05;
	else
		data->enemies[i].pos_x -= 0.05;
	if ((data->frameid / 100) % 2)
		data->enemies[i].pos_y += 0.05;
	else
		data->enemies[i].pos_y -= 0.05;
}

void	calculate_enemy_positions(t_data *data)
{
	int		i;
	double	dx;
	double	dy;

	i = 0;
	while (i < data->enemy_count)
	{
		//process_ennemy_movement(data, i);
		if (data->enemies[i].is_active)
		{
			dx = data->enemies[i].pos_x - data->player.pos_x;
			dy = data->enemies[i].pos_y - data->player.pos_y;
			data->enemies[i].distance = sqrt(dx * dx + dy * dy);
			data->enemies[i].angle = atan2(dy, dx) - \
				atan2(data->player.dir_y, data->player.dir_x);
			while (data->enemies[i].angle > M_PI)
				data->enemies[i].angle -= 2 * M_PI;
			while (data->enemies[i].angle < -M_PI)
				data->enemies[i].angle += 2 * M_PI;
		}
		i++;
	}
}

void	draw_sprite(t_data *data, t_enemy *enemy)
{
	int		sprite_height;
	int		sprite_width;
	int		draw_start_y;
	int		draw_end_y;
	int		draw_start_x;
	int		draw_end_x;
	int		sprite_screen_x;
	double	transform_x;
	double	transform_y;
	double	inv_det;
	int		v_move_screen;
	int		tex_x;
	int		tex_y;
	int		color;
	int		stripe;
	t_img	*texture;

	texture = &data->textures.enemy;
	double sprite_x = enemy->pos_x - data->player.pos_x;
	double sprite_y = enemy->pos_y - data->player.pos_y;
	inv_det = 1.0 / (data->player.plane_x * data->player.dir_y - \
		data->player.dir_x * data->player.plane_y);
	transform_x = inv_det * (data->player.dir_y * sprite_x - \
		data->player.dir_x * sprite_y);
	transform_y = inv_det * (-data->player.plane_y * sprite_x + \
		data->player.plane_x * sprite_y);
	sprite_screen_x = (int)((WIN_WIDTH / 2) * \
		(1 + transform_x / transform_y));
	double scaled_height = ENEMY_DEFAULT_HEIGHT * enemy->scale * ENEMY_SCALE;
	double scaled_width = ENEMY_DEFAULT_WIDTH * enemy->scale * ENEMY_SCALE;
	sprite_height = abs((int)(WIN_HEIGHT / transform_y * scaled_height / 64));
	sprite_width = abs((int)(WIN_HEIGHT / transform_y * scaled_width / 64));
	v_move_screen = (int)(enemy->z_offset / transform_y);
	draw_start_y = -sprite_height / 2 + WIN_HEIGHT / 2 + v_move_screen;
	if (draw_start_y < 0) 
		draw_start_y = 0;
	draw_end_y = sprite_height / 2 + WIN_HEIGHT / 2 + v_move_screen;
	if (draw_end_y >= WIN_HEIGHT)
		draw_end_y = WIN_HEIGHT - 1;
	draw_start_x = -sprite_width / 2 + sprite_screen_x;
	if (draw_start_x < 0)
		draw_start_x = 0;
	draw_end_x = sprite_width / 2 + sprite_screen_x;
	if (draw_end_x >= WIN_WIDTH)
		draw_end_x = WIN_WIDTH - 1;
	stripe = draw_start_x;
	while (stripe < draw_end_x)
	{
		tex_x = (int)(256 * (stripe - (-sprite_width / 2 + sprite_screen_x)) * \
			texture->width / sprite_width) / 256;
		if (transform_y > 0 && stripe >= 0 && stripe < WIN_WIDTH && \
			transform_y < data->z_buffer[stripe])
		{
			int y = draw_start_y;
			while (y < draw_end_y)
			{
				tex_y = ((y - (WIN_HEIGHT / 2 + v_move_screen) + sprite_height / 2) * \
					texture->height) / sprite_height;
				color = *(unsigned int*)(texture->addr + \
					(tex_y * texture->line_length + \
					tex_x * (texture->bits_per_pixel / 8)));
				if ((color & 0x00FFFFFF) != 0)
					my_mlx_pixel_put(&data->img, stripe, y, color);
				y++;
			}
		}
		stripe++;
	}
}

void	draw_enemies(t_data *data)
{
	int	i;

	calculate_enemy_positions(data);
	for (i = 1; i < data->enemy_count; i++)
	{
		t_enemy temp = data->enemies[i];
		int j = i - 1;
		while (j >= 0 && data->enemies[j].distance < temp.distance)
		{
			data->enemies[j + 1] = data->enemies[j];
			j--;
		}
		data->enemies[j + 1] = temp;
	}

	for (i = 0; i < data->enemy_count; i++)
	{
		if (data->enemies[i].is_active)
		{
			if (fabs(data->enemies[i].angle) < M_PI / 3)
			{
				draw_sprite(data, &data->enemies[i]);
			}
		}
	}
}
