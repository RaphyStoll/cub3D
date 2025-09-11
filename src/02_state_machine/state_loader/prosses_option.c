/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_option.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 00:11:08 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 00:11:13 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	display_centered_img(t_data *data, t_img *img);
static bool	load_options_menu(t_data *data);

bool	prosses_option(t_data *data)
{
	mlx_clear_window(data->mlx, data->win);
	mlx_hook(data->win, 2, 1L << 0, handle_key_option_menu, data);
	sound_stop_menu(data);
	data->menu.sounds_loaded = false;
	if (data->menu.sounds_loaded == false)
	{
		sound_play_loop(data,
			(t_sound_loop_args){.buffer_id = data->sounds.menu_select_option,
			.volume = VOLUME_MENU, .is_3d = false,
			.out_src = &data->sounds.src_menu_select_option});
		data->menu.sounds_loaded = true;
	}
	if (!load_options_menu(data))
		return (false);
	return (true);
}

static bool	load_options_menu(t_data *data)
{
	static int	i = 0;

	if (i == 0)
	{
		i++;
		display_centered_img(data, &data->menu.option_menu1);
	}
	else if (i == 1)
	{
		display_centered_img(data, &data->menu.option_menu2);
		i = 0;
	}
	return (true);
}

static void	display_centered_img(t_data *data, t_img *img)
{
	int	x;
	int	y;

	if (!data || !data->mlx || !data->win || !img || !img->img)
	{
		print_debug("Error: Invalid image provided to display_centered_img.\n");
		return ;
	}
	x = (WIN_WIDTH - img->width) / 2;
	y = (WIN_HEIGHT - img->height) / 2;
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
}
