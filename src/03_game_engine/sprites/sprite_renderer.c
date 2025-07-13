/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_renderer.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 18:04:19 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 18:11:53 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	sort_sprites_by_distance(t_data *data)
{
	int			i;
	int			j;
	t_sprite	temp;

	i = 1;
	while (i < data->sprite_count)
	{
		temp = data->sprites[i];
		j = i - 1;
		while (j >= 0 && data->sprites[j].distance < temp.distance)
		{
			data->sprites[j + 1] = data->sprites[j];
			j--;
		}
		data->sprites[j + 1] = temp;
		i++;
	}
}

static void	render_visible_sprites(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->sprite_count)
	{
		if (data->sprites[i].is_active)
		{
			if (fabs(data->sprites[i].angle) < M_PI / 2)
			{
				draw_sprite_from_texture(data, &data->sprites[i]);
			}
		}
		i++;
	}
}

void	draw_sprites(t_data *data)
{
	calculate_sprite_positions(data);
	sort_sprites_by_distance(data);
	render_visible_sprites(data);
}
