/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_waited.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#ifdef __EMSCRIPTEN__

void		web_secret_end(void);
#else

static void	web_secret_end(void)
{
}
#endif

static int	wait_in_menu(t_data *data);
static void	draw_hint(t_data *data);
static int	handle_key_waited(const int keycode, t_data *data);

/* Who touches nothing in the menu for long enough wins without playing. */
void	start_waiting(t_data *data)
{
	data->waiting.since = get_time_in_ms();
	data->waiting.hinted = false;
	mlx_loop_hook(data->mlx, wait_in_menu, data);
}

static int	wait_in_menu(t_data *data)
{
	unsigned long	waited;

	if (data->state != MENU)
		return (0);
	usleep(WAIT_SLEEP_US);
	waited = get_time_in_ms() - data->waiting.since;
	if (waited >= WAIT_END_MS)
	{
		data->state = WAITED;
		state_machine(data);
	}
	else if (waited >= WAIT_END_MS / 2 && !data->waiting.hinted)
	{
		data->waiting.hinted = true;
		draw_hint(data);
	}
	return (0);
}

static void	draw_hint(t_data *data)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	t_img		img;

	img.width = text_width("STILL THERE?", unit);
	img.height = 7 * unit;
	img.img = mlx_new_image(data->mlx, img.width, img.height);
	if (!img.img)
		return ;
	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel,
			&img.line_length, &img.endian);
	fill_rect(&img, (t_area){0, 0, img.width, img.height}, 0xFFFFFF);
	draw_text(&img, (t_text){0, 0, unit, 0x595959}, "STILL THERE?");
	mlx_put_image_to_window(data->mlx, data->win, img.img,
		(WIN_WIDTH - img.width) / 2, WIN_HEIGHT - 10 * unit);
	mlx_destroy_image(data->mlx, img.img);
}

bool	prosses_waited(t_data *data)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);

	if (!draw_end_picture(data, "assets/server_room/waited.xpm",
			"ENTER: MENU"))
		return (false);
	mlx_hook(data->win, 2, 1L << 0, handle_key_waited, data);
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, 10 * unit, 3 * unit,
		0xFFD23F}, "YOU WON");
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, 36 * unit, unit,
		0xFFFFFF}, "BY NOT PLAYING");
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
	web_secret_end();
	return (true);
}

static int	handle_key_waited(const int keycode, t_data *data)
{
	if (keycode == KEY_ESC || keycode == KEY_ENTER || keycode == KEY_E)
	{
		data->state = MENU;
		state_machine(data);
	}
	return (0);
}
