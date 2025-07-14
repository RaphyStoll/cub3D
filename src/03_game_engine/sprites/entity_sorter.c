/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_sorter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:12:38 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:12:40 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	add_sprites_to_entities(t_data *data, t_entity *entities,
	int *count)
{
	int	i;

	i = 0;
	while (i < data->sprite_count)
	{
		if (data->sprites[i].is_active)
		{
			if (fabs(data->sprites[i].angle) < M_PI / 2)
			{
				entities[*count].type = ENTITY_TYPE_SPRITE;
				entities[*count].index = i;
				entities[*count].distance = data->sprites[i].distance;
				entities[*count].pos_x = data->sprites[i].pos_x;
				entities[*count].pos_y = data->sprites[i].pos_y;
				(*count)++;
			}
		}
		i++;
	}
}

static void	add_enemies_to_entities(t_data *data, t_entity *entities,
	int *count)
{
	int	i;

	i = 0;
	while (i < data->enemy_count)
	{
		if (data->enemies[i].is_active)
		{
			if (fabs(data->enemies[i].angle) < M_PI / 3)
			{
				entities[*count].type = ENTITY_TYPE_ENEMY;
				entities[*count].index = i;
				entities[*count].distance = data->enemies[i].distance;
				entities[*count].pos_x = data->enemies[i].pos_x;
				entities[*count].pos_y = data->enemies[i].pos_y;
				(*count)++;
			}
		}
		i++;
	}
}

void	sort_entities_by_distance(t_entity *entities, int entity_count)
{
	int			i;
	int			j;
	t_entity	temp;

	i = 1;
	while (i < entity_count)
	{
		temp = entities[i];
		j = i - 1;
		while (j >= 0 && entities[j].distance < temp.distance)
		{
			entities[j + 1] = entities[j];
			j--;
		}
		entities[j + 1] = temp;
		i++;
	}
}

int	collect_entities(t_data *data, t_entity *entities)
{
	int	entity_count;

	entity_count = 0;
	calculate_sprite_positions(data);
	add_sprites_to_entities(data, entities, &entity_count);
	add_enemies_to_entities(data, entities, &entity_count);
	return (entity_count);
}
