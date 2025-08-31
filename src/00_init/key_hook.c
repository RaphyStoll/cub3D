/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 19:40:33 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 13:53:05 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

void	key_hook(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	/* Mouse move (event 6 on X11, handled by generic mlx_hook on mac too) */
	mlx_hook(data->win, 6, 1L << 6, handle_mouse_move, data);
	/* Mouse buttons if needed later */
	mlx_mouse_hook(data->win, handle_mouse_button, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop_hook(data->mlx, render_key, data);
	/* Hide and center cursor for relative-style mouselook */
	mlx_mouse_hide();
	mlx_mouse_move(data->win, WIN_WIDTH / 2, WIN_HEIGHT / 2);
	mlx_loop(data->mlx);
}
