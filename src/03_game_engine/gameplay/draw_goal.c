/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_goal.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_message(t_data *data, int unit);

/* One picture for each thing to collect, dark until it is found. */
void	draw_goal(t_data *data)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	const int	size = 16 * unit;
	t_img		*icon;
	int			i;

	if (!data->goal.active || data->death.isdead)
		return ;
	icon = get_sprite_texture(data, GOAL_ITEM);
	i = -1;
	while (icon && ++i < data->goal.total)
		draw_scaled(&data->img, icon, (t_area){4 * unit + i * size,
			WIN_HEIGHT - size - 4 * unit, size, size}, i < data->goal.found);
	if (data->goal.message_left > 0)
		draw_message(data, unit);
}

static void	draw_message(t_data *data, int unit)
{
	const int	left = data->goal.total - data->goal.found;
	char		text[32];
	t_text		t;
	int			width;

	if (left == 0)
		snprintf(text, sizeof(text), "THE EXIT IS OPEN!");
	else if (left == 1)
		snprintf(text, sizeof(text), "ONE MORE TO FIND");
	else
		snprintf(text, sizeof(text), "FIND %d MORE", left);
	if (data->goal.found == 0)
		snprintf(text, sizeof(text), "FIND THEM ALL: %d", left);
	t = (t_text){WIN_WIDTH / 2, 12 * unit, unit, 0xFFFFFF};
	width = text_width(text, unit) + 10 * unit;
	fill_rect(&data->img, (t_area){(WIN_WIDTH - width) / 2, 7 * unit, width,
		17 * unit}, 0x101018);
	draw_centered(&data->img, t, text);
}
