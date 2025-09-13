/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_menu.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:25:17 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 17:26:13 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	sound_stop(t_data *data);

void	cleanup_menu(t_data *data)
{
	if (data->menu.background.img)
		mlx_destroy_image(data->mlx, data->menu.background.img);
	if (data->menu.title.img)
		mlx_destroy_image(data->mlx, data->menu.title.img);
	if (data->menu.start_button.img)
		mlx_destroy_image(data->mlx, data->menu.start_button.img);
	if (data->menu.start_button_hover.img)
		mlx_destroy_image(data->mlx, data->menu.start_button_hover.img);
	if (data->menu.option_button.img)
		mlx_destroy_image(data->mlx, data->menu.option_button.img);
	if (data->menu.option_button_hover.img)
		mlx_destroy_image(data->mlx, data->menu.option_button_hover.img);
	if (data->menu.exit_button.img)
		mlx_destroy_image(data->mlx, data->menu.exit_button.img);
	if (data->menu.exit_button_hover.img)
		mlx_destroy_image(data->mlx, data->menu.exit_button_hover.img);
	if (data->menu.option_menu1.img)
		mlx_destroy_image(data->mlx, data->menu.option_menu1.img);
	if (data->menu.option_menu2.img)
		mlx_destroy_image(data->mlx, data->menu.option_menu2.img);
	sound_stop(data);
}

static void	sound_stop(t_data *data)
{
	if (data->sounds.src_menu)
		sound_stop_source(data, data->sounds.src_menu);
	if (data->sounds.src_menu_select_exit)
		sound_stop_source(data, data->sounds.src_menu_select_exit);
	if (data->sounds.src_menu_select_game)
		sound_stop_source(data, data->sounds.src_menu_select_game);
	if (data->sounds.src_menu_select_option)
		sound_stop_source(data, data->sounds.src_menu_select_option);
}
