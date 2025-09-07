/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   option_menu.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 16:29:44 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 18:04:21 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	display_centered_img(t_data *data, t_img *img)
{
	int	x;
	int	y;
	
	if (!data || !data->mlx || !data->win ||!img || !img->img)
	{
		print_debug("Error: Invalid image provided to display_centered_img.\n");
		return ;
	}
	x = (WIN_WIDTH - img->width) / 2;
	y = (WIN_HEIGHT - img->height) / 2;
	printf("ici	\n");
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
	printf("ici2	\n");
}

bool	load_options_menu(t_data *data)
{
	static int	i = 0;

	if (i == 0)
	{
		audio_stop_all_sources(&data->audio_system);
		data->menu.sounds_loaded = false;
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