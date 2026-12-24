/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aa_switch.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "types.h"
#include "keycodes.h"
#include "cub3d.h"
#include "libft.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static void	perform_aa(t_data *data);

void	aa_switch(t_data *data)
{
	const unsigned long	start = get_real_time_us();

	if (data->aa.config.enabled)
		perform_aa(data);
	data->aa.stats.frame_time_us += get_real_time_us() - start;
	aa_guard(data);
	draw_aa_notice(data);
	mlx_put_image_to_window(data->mlx, data->win,
		data->img.img, 0, 0);
	return ;
}

// FSAA, MSAA, SSAA et CSAA se font dans render_scene
static void	perform_aa(t_data *data)
{
	if (data->aa.stats.current_algo == BILINEAR)
		perform_bilinear(data);
	else if (data->aa.stats.current_algo == BILINEAR_OPTIMIZED)
		perform_bilinear_optimized(data);
	else if (data->aa.stats.current_algo == TRILINEAR)
		perform_trilinear(data);
	else if (data->aa.stats.current_algo == FXAA)
		perform_fxaa(data);
	else if (data->aa.stats.current_algo == MLAA)
		perform_mlaa(data);
	else if (data->aa.stats.current_algo == SMAA)
		perform_smaa(data);
	else if (data->aa.stats.current_algo == TAA)
		perform_taa(data);
}
