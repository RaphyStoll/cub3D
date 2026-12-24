/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_select.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_row(t_data *data, int index, t_area r);

bool	prosses_select(t_data *data)
{
	mlx_loop_hook(data->mlx, NULL, NULL);
	mlx_hook(data->win, 2, 1L << 0, handle_key_select, data);
	draw_select(data);
	return (true);
}

/* The list scrolls to keep the chosen map in sight. */
void	draw_select(t_data *data)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	t_area		r;
	int			first;
	int			i;

	fill_rect(&data->img, (t_area){0, 0, WIN_WIDTH, WIN_HEIGHT}, 0xFFFFFF);
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, 14 * unit, 2 * unit, 0},
		"CHOOSE A MAP");
	first = fmax(0, data->map_index - SELECT_ROWS + 1);
	r.width = fmin(200 * unit, WIN_WIDTH - 8 * unit);
	r.height = 22 * unit;
	r.x = (WIN_WIDTH - r.width) / 2;
	i = -1;
	while (++i < SELECT_ROWS && first + i < data->map_count)
	{
		r.y = (42 + 29 * i) * unit;
		draw_row(data, first + i, r);
	}
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, 166 * unit, unit, 0},
		"ENTER: PLAY   ESC: MENU");
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
}

static void	draw_row(t_data *data, int index, t_area r)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	const int	border = fmax(1, unit);
	char		name[32];
	int			color;

	map_name(data->map_paths[index], name, sizeof(name));
	color = 0xE6E6E6;
	if (index == data->map_index)
		color = 0xFFD23F;
	fill_rect(&data->img, r, 0);
	fill_rect(&data->img, (t_area){r.x + border, r.y + border,
		r.width - 2 * border, r.height - 2 * border}, color);
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, r.y + 7 * unit, unit, 0},
		name);
	if (index == data->map_index)
		draw_text(&data->img, (t_text){r.x + 6 * unit, r.y + 7 * unit, unit, 0},
			">");
}
