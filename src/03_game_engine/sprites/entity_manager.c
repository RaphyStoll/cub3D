/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:45:18 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:11:53 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static t_entity	*allocate_entities(t_data *data, int *max_entities)
{
	*max_entities = data->sprite_count + data->enemy_count;
	if (*max_entities <= 0)
		return (NULL);
	return ((t_entity *)malloc(sizeof(t_entity) * (*max_entities)));
}

static void	render_entities(t_data *data, t_entity *entities, int entity_count)
{
	int	i;

	i = 0;
	while (i < entity_count)
	{
		if (entities[i].type == ENTITY_TYPE_SPRITE)
			draw_sprite_from_texture(data, &data->sprites[entities[i].index]);
		else if (entities[i].type == ENTITY_TYPE_ENEMY)
			draw_sprite(data, &data->enemies[entities[i].index]);
		i++;
	}
}

void	draw_all_entities(t_data *data)
{
	t_entity	*entities;
	int			entity_count;
	int			max_entities;

	entities = allocate_entities(data, &max_entities);
	if (!entities)
		return ;
	entity_count = collect_entities(data, entities);
	if (entity_count == 0)
	{
		free(entities);
		return ;
	}
	sort_entities_by_distance(entities, entity_count);
	render_entities(data, entities, entity_count);
	free(entities);
}
