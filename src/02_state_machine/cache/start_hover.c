/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_hover.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 21:59:32 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 00:36:47 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void screen_start_hover(t_data *data)
{
	printf("start hover\n");
	if (!data)
		return ;
	mlx_clear_window(data->mlx, data->win);
	put_menu_background(data);
	put_menu_title(data);
	put_menu_start_button_hover(data);
	put_menu_option_button(data);
	put_menu_exit_button(data);
}