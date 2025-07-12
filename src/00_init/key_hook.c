/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:27:34 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/12 18:32:53 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "../../libs/render2d/render_2d.h"
#include "cub3d.h"

void	key_hook(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop_hook(data->mlx, render_key, data);
	mlx_loop(data->mlx);
}
