/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   end_screen.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#ifdef __EMSCRIPTEN__

void		web_won(void);
#else

static void	web_won(void)
{
}
#endif

static void	draw_time(t_data *data, int unit);

/* A picture that fills the window, above what can be done next. */
bool	draw_end_picture(t_data *data, char *path, const char *next)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	double		ratio;
	t_img		img;

	if (!load_image(&img, path, data))
		return (false);
	mlx_loop_hook(data->mlx, NULL, NULL);
	ratio = fit_ratio(img.width, img.height);
	fill_rect(&data->img, (t_area){0, 0, WIN_WIDTH, WIN_HEIGHT}, 0);
	draw_scaled(&data->img, &img, (t_area){(WIN_WIDTH - img.width * ratio) / 2,
		(WIN_HEIGHT - img.height * ratio) / 2,
		img.width * ratio, img.height * ratio}, true);
	mlx_destroy_image(data->mlx, img.img);
	fill_rect(&data->img, (t_area){0, WIN_HEIGHT - 20 * unit, WIN_WIDTH,
		20 * unit}, 0x101018);
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, WIN_HEIGHT - 14 * unit,
		unit, 0xFFFFFF}, next);
	return (true);
}

/* With the time when the map is won. */
bool	show_end_screen(t_data *data, char *path)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	const char	*next[2] = {"ENTER: PLAY AGAIN   ESC: QUIT",
		"ENTER: PLAY AGAIN   ESC: MAPS"};

	if (!draw_end_picture(data, path, next[data->map_count > 1]))
		return (false);
	mlx_hook(data->win, 2, 1L << 0, handle_key_end, data);
	if (data->state == WON)
		draw_time(data, unit);
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
	return (true);
}

static void	draw_time(t_data *data, int unit)
{
	const int	seconds = data->goal.elapsed / 1000;
	char		text[32];

	snprintf(text, sizeof(text), "TIME %d:%02d", seconds / 60, seconds % 60);
	fill_rect(&data->img, (t_area){WIN_WIDTH / 2 - 60 * unit,
		WIN_HEIGHT - 42 * unit, 120 * unit, 22 * unit}, 0x101018);
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, WIN_HEIGHT - 38 * unit,
		2 * unit, 0xFFD23F}, text);
}

bool	prosses_won(t_data *data)
{
	if (!show_end_screen(data, "assets/server_room/win.xpm"))
		return (false);
	web_won();
	return (true);
}
