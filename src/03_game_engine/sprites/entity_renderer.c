/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_renderer.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:13:37 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:13:37 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	process_ennemy_movement(t_data *data, int i)
{
	if ((data->frameid / 100) % 2)
		data->enemies[i].pos_x += 0.05;
	else
		data->enemies[i].pos_x -= 0.05;
	if ((data->frameid / 100) % 2)
		data->enemies[i].pos_y += 0.05;
	else
		data->enemies[i].pos_y -= 0.05;
}


static void	calculate_entity_positions(t_data *data, t_entity *entities, int *entity_count)
{
	int		i;
	double	dx;
	double	dy;
	int		count;

	count = 0;
	for (i = 0; i < data->sprite_count; i++)
	{
		if (data->sprites[i].is_active)
		{
			dx = data->sprites[i].pos_x - data->player.pos_x;
			dy = data->sprites[i].pos_y - data->player.pos_y;
			data->sprites[i].distance = sqrt(dx * dx + dy * dy);
			data->sprites[i].angle = atan2(dy, dx) - 
				atan2(data->player.dir_y, data->player.dir_x);
			while (data->sprites[i].angle > M_PI)
				data->sprites[i].angle -= 2 * M_PI;
			while (data->sprites[i].angle < -M_PI)
				data->sprites[i].angle += 2 * M_PI;
			if (fabs(data->sprites[i].angle) < M_PI / 2)
			{
				entities[count].type = ENTITY_TYPE_SPRITE;
				entities[count].index = i;
				entities[count].distance = data->sprites[i].distance;
				entities[count].pos_x = data->sprites[i].pos_x;
				entities[count].pos_y = data->sprites[i].pos_y;
				count++;
			}
		}
	}
	for (i = 0; i < data->enemy_count; i++)
	{
		if (data->enemies[i].is_active)
		{
			process_ennemy_movement(data, i);
			dx = data->enemies[i].pos_x - data->player.pos_x;
			dy = data->enemies[i].pos_y - data->player.pos_y;
			data->enemies[i].distance = sqrt(dx * dx + dy * dy);
			data->enemies[i].angle = atan2(dy, dx) - 
				atan2(data->player.dir_y, data->player.dir_x);
			while (data->enemies[i].angle > M_PI)
				data->enemies[i].angle -= 2 * M_PI;
			while (data->enemies[i].angle < -M_PI)
				data->enemies[i].angle += 2 * M_PI;
			if (fabs(data->enemies[i].angle) < M_PI / 3)
			{
				entities[count].type = ENTITY_TYPE_ENEMY;
				entities[count].index = i;
				entities[count].distance = data->enemies[i].distance;
				entities[count].pos_x = data->enemies[i].pos_x;
				entities[count].pos_y = data->enemies[i].pos_y;
				count++;
			}
		}
	}
	*entity_count = count;
}

static void	sort_entities_by_distance(t_entity *entities, int entity_count)
{
	int			i;
	int			j;
	t_entity	temp;

	for (i = 1; i < entity_count; i++)
	{
		temp = entities[i];
		j = i - 1;
		while (j >= 0 && entities[j].distance < temp.distance)
		{
			entities[j + 1] = entities[j];
			j--;
		}
		entities[j + 1] = temp;
	}
}

void	draw_all_entities(t_data *data)
{
	t_entity	*entities;
	int			entity_count;
	int			max_entities;
	int			i;

	max_entities = data->sprite_count + data->enemy_count;
	if (max_entities <= 0)
		return ;
	entities = (t_entity *)malloc(sizeof(t_entity) * max_entities);
	if (!entities)
	{
		printf_debug("Error: Failed to allocate memory for entity sorting\n");
		return ;
	}
	entity_count = 0;
	calculate_entity_positions(data, entities, &entity_count);
	if (entity_count == 0)
	{
		free(entities);
		return ;
	}
	sort_entities_by_distance(entities, entity_count);
	for (i = 0; i < entity_count; i++)
	{
		if (entities[i].type == ENTITY_TYPE_SPRITE)
			draw_sprite_from_texture(data, &data->sprites[entities[i].index]);
		else if (entities[i].type == ENTITY_TYPE_ENEMY)
			draw_sprite(data, &data->enemies[entities[i].index]);
	}
	free(entities);
}
