/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 13:25:13 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 15:54:18 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "cub3d.h"

void	key_hook(t_data *data)
{
	mlx_hook(data->win, 2, 1L << 0, handle_key, data);
	mlx_hook(data->win, 3, 1L << 1, handle_key_release, data);
	mlx_hook(data->win, 17, 0, exit_handler, data);
	mlx_loop_hook(data->mlx, render_key, data);
	mlx_loop(data->mlx);
}
