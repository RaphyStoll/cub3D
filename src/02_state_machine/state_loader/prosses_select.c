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

// mesures prises sur Title.xpm et Start.xpm, a leur taille d'origine
#define TITLE_TEXT_Y 72
#define TITLE_UNIT 12.3
#define TITLE_LINE_X 32
#define TITLE_LINE_Y 189
#define TITLE_LINE_HEIGHT 15
#define BUTTON_TEXT_Y 59
#define BUTTON_UNIT 9.2
#define BUTTON_SIDE 44
#define BUTTON_BORDER 24

static void	draw_title(t_data *data, double ratio);
static int	button_width(t_data *data, double ratio);
static void	draw_row(t_data *data, int index, t_area r, double ratio);

bool	prosses_select(t_data *data)
{
	mlx_loop_hook(data->mlx, NULL, NULL);
	play_menu_music(data);
	mlx_hook(data->win, 2, 1L << 0, handle_key_select, data);
	draw_select(data);
	return (true);
}

// memes images et memes positions que le menu principal
void	draw_select(t_data *data)
{
	const double	ratio = fit_ratio(MENU_DESIGN_WIDTH, MENU_DESIGN_HEIGHT);
	const int		first = fmax(0, data->map_index - SELECT_ROWS + 1);
	t_area			r;
	int				i;

	calculate_menu_positions(data);
	fill_rect(&data->img, (t_area){0, 0, WIN_WIDTH, WIN_HEIGHT}, 0xFFFFFF);
	draw_title(data, ratio);
	r.width = button_width(data, ratio);
	r.height = data->menu.start_button.height;
	r.x = (WIN_WIDTH - r.width) / 2;
	i = first - 1;
	while (++i < data->map_count && i < first + SELECT_ROWS)
	{
		r.y = data->menu.start_y + (i - first)
			* (data->menu.option_y - data->menu.start_y);
		draw_row(data, i, r, ratio);
	}
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
}

static void	draw_title(t_data *data, double ratio)
{
	const int	width = data->menu.title.width - 2 * TITLE_LINE_X * ratio;

	draw_menu_text(&data->img, (t_menu_text){WIN_WIDTH / 2.0,
		data->menu.title_y + TITLE_TEXT_Y * ratio, TITLE_UNIT * ratio},
		"choose a map");
	fill_rect(&data->img, (t_area){(WIN_WIDTH - width) / 2,
		data->menu.title_y + TITLE_LINE_Y * ratio, width,
		TITLE_LINE_HEIGHT * ratio}, 0);
}

// largeur du bouton Start, ou plus si un nom de carte n'y tient pas
static int	button_width(t_data *data, double ratio)
{
	char	name[MAP_NAME_SIZE];
	double	width;
	int		i;

	width = data->menu.start_button.width;
	i = -1;
	while (++i < data->map_count)
	{
		map_name(data->map_paths[i], name, sizeof(name));
		width = fmax(width, menu_text_width(name, BUTTON_UNIT * ratio)
				+ 2 * BUTTON_SIDE * ratio);
	}
	return (fmin(width, WIN_WIDTH));
}

// bords copies de l'image du menu ; sa colonne sans texte remplit le milieu
static void	draw_row(t_data *data, int index, t_area r, double ratio)
{
	const t_img	*art = &data->menu.start_button;
	const int	side = BUTTON_BORDER * ratio;
	char		name[MAP_NAME_SIZE];
	int			from;
	int			i;

	if (index == data->map_index)
		art = &data->menu.start_button_hover;
	i = -1;
	while (++i < r.width * r.height)
	{
		from = fmin(i % r.width, side);
		if (r.width - i % r.width <= side)
			from = art->width - r.width + i % r.width;
		put_pixel(&data->img, r.x + i % r.width, r.y + i / r.width,
			get_img_color(art, from, i / r.width));
	}
	map_name(data->map_paths[index], name, sizeof(name));
	draw_menu_text(&data->img, (t_menu_text){WIN_WIDTH / 2.0,
		r.y + BUTTON_TEXT_Y * ratio, fmin(BUTTON_UNIT * ratio,
			(r.width - 2 * BUTTON_SIDE * ratio) / menu_text_width(name, 1))},
		name);
}
