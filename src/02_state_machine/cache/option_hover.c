/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   option_hover.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 21:59:32 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 00:36:50 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void screen_option_hover(t_data *data)
{
	printf("option hover\n");
	if (!data)
		return ;
	mlx_clear_window(data->mlx, data->win);
	put_menu_background(data);
	put_menu_title(data);
	put_menu_start_button(data);
	put_menu_option_button_hover(data);
	put_menu_exit_button(data);
}