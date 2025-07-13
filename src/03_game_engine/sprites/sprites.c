/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:22:26 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:35:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	add_sprite(t_data *data, double x, double y, char type)
{
	if (!data)
	{
		printf_debug("Error: data is NULL in add_sprite\n");
		return (1);
	}
	
	if (!data->sprites)
	{
		printf_debug("Initializing sprites array in add_sprite\n");
		data->sprites = (t_sprite *)safe_malloc(sizeof(t_sprite) * data->max_sprites, data);
		if (!data->sprites)
		{
			printf_debug("Error: Failed to allocate sprites array\n");
			return (1);
		}
		ft_memset(data->sprites, 0, sizeof(t_sprite) * data->max_sprites);
	}
	
	if (data->sprite_count >= data->max_sprites)
	{
		printf_debug("Warning: Maximum number of sprites reached (%d)\n", \
			data->max_sprites);
		return (1);
	}
	x += DELTA_X;
	y += DELTA_Y;
	data->sprites[data->sprite_count].pos_x = x;
	data->sprites[data->sprite_count].pos_y = y;
	data->sprites[data->sprite_count].type = type;
	data->sprites[data->sprite_count].is_active = 1;
	data->sprites[data->sprite_count].scale = 1.0;
	data->sprites[data->sprite_count].z_offset = 0;
	if (type == 'I')
	data->sprites[data->sprite_count].z_offset = 10.0;
	data->sprite_count++;
	printf_debug("Added sprite type '%c' at (%.2f, %.2f), total: %d\n", \
		type, x, y, data->sprite_count);
	return (0);
}

void	calculate_sprite_positions(t_data *data)
{
	int		i;
	double	dx;
	double	dy;

	i = 0;
	while (i < data->sprite_count)
	{
		if (data->sprites[i].is_active)
		{
			dx = data->sprites[i].pos_x - data->player.pos_x;
			dy = data->sprites[i].pos_y - data->player.pos_y;
			data->sprites[i].distance = sqrt(dx * dx + dy * dy);
			data->sprites[i].angle = atan2(dy, dx) - \
				atan2(data->player.dir_y, data->player.dir_x);
			while (data->sprites[i].angle > M_PI)
				data->sprites[i].angle -= 2 * M_PI;
			while (data->sprites[i].angle < -M_PI)
				data->sprites[i].angle += 2 * M_PI;
		}
		i++;
	}
}

t_img	*get_sprite_texture(t_data *data, char type)
{
	int	index;

	if (type == 'X')
		return (&data->textures.enemy);
	else if (type >= '2' && type <= '9')
	{
		index = type - '2';
		if (index >= 0 && index < 8 && data->textures.sprites[index].img)
			return (&data->textures.sprites[index]);
	}
	printf_debug("Warning: No texture found for sprite type '%c'\n", type);
	return (NULL);
}

void	process_sprite_movement(t_data *data, t_sprite *sprite)
{
	return ;
	if ((data->frameid / 100) % 2)
		sprite->pos_x += 0.05;
	else
		sprite->pos_x -= 0.05;
	if ((data->frameid / 100) % 2)
		sprite->pos_y += 0.05;
	else
		sprite->pos_y -= 0.05;
}

void	draw_sprite_from_texture(t_data *data, t_sprite *sprite)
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

	texture = get_sprite_texture(data, sprite->type);
	if (!texture || !texture->img)
	{
		printf_debug("Skipping sprite of type '%c' - no texture available\n", sprite->type);
		return ;
	}
	process_sprite_movement(data, sprite);
	double sprite_x = sprite->pos_x - data->player.pos_x;
	double sprite_y = sprite->pos_y - data->player.pos_y;
	inv_det = 1.0 / (data->player.plane_x * data->player.dir_y - \
		data->player.dir_x * data->player.plane_y);
	transform_x = inv_det * (data->player.dir_y * sprite_x - \
		data->player.dir_x * sprite_y);
	transform_y = inv_det * (-data->player.plane_y * sprite_x + \
		data->player.plane_x * sprite_y);
	sprite_screen_x = (int)((WIN_WIDTH / 2) * \
		(1 + transform_x / transform_y));
	sprite_height = abs((int)(WIN_HEIGHT / transform_y * sprite->scale));
	sprite_width = abs((int)(WIN_HEIGHT / transform_y * sprite->scale));
	v_move_screen = (int)(sprite->z_offset / transform_y);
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

int	process_map_for_sprites(t_data *data)
{
	int		y;
	int		x;
	char	cell;
	int		sprite_count;
	int		enemy_count;

	printf_debug("\n=== Processing map for sprites ===\n");
	sprite_count = 0;
	enemy_count = 0;
	if (!data || !data->map.grid)
	{
		printf_debug("Warning: Cannot process sprites - map grid is NULL\n");
		return (1);
	}
	y = 0;
	while (y < data->map.height && data->map.grid[y])
	{
		x = 0;
		size_t row_len = ft_strlen(data->map.grid[y]);
		while (x < (int)row_len)
		{
			cell = data->map.grid[y][x];
			if (cell >= '2' && cell <= '9')
			{
				if (add_sprite(data, x + 0.5, y + 0.5, cell) == 0)
					sprite_count++;
				data->map.grid[y][x] = '0';
			}
			else if (cell == 'X')
			{
				if (data->map.enemy_texture)
				{
					add_enemy(data, x, y);
					enemy_count++;
					data->map.grid[y][x] = '0';
				}
			}
			x++;
		}
		y++;
	}
	printf_debug("Found %d decorative sprites and %d enemies\n", 
		sprite_count, enemy_count);
	printf_debug("=== Sprite processing complete ===\n\n");
	return (0);
}

void	draw_sprites(t_data *data)
{
	int	i;

	calculate_sprite_positions(data);

	for (i = 1; i < data->sprite_count; i++)
	{
		t_sprite temp = data->sprites[i];
		int j = i - 1;
		while (j >= 0 && data->sprites[j].distance < temp.distance)
		{
			data->sprites[j + 1] = data->sprites[j];
			j--;
		}
		data->sprites[j + 1] = temp;
	}

	for (i = 0; i < data->sprite_count; i++)
	{
		if (data->sprites[i].is_active)
		{
			if (fabs(data->sprites[i].angle) < M_PI / 2)
			{
				draw_sprite_from_texture(data, &data->sprites[i]);
			}
		}
	}
}
