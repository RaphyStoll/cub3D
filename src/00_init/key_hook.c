/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:22:05 by blucken           #+#    #+#             */
/*   Updated: 2025/09/07 23:05:57 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"


//TODO: debug la souris
void	key_hook(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	//mlx_hook(data->win, 6, 1L << 6, handle_mouse_move, data);
	//mlx_mouse_hook(data->win, handle_mouse_button, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop_hook(data->mlx, render_key, data);
	//mouse_hide(data->mlx, data->win);
	//move_mouse_to_center(data->mlx, data->win, WIN_WIDTH, WIN_HEIGHT);
	mlx_loop(data->mlx);
}
