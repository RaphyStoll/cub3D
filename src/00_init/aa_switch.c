/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aa_switch.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:54:31 by blucken          ###   ########.fr       */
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

void	aa_switch(t_data *data)
{
	if (data->aa.stats.current_algo == BILINEAR)
		perform_bilinear(data);
	else if (data->aa.stats.current_algo == BILINEAR_OPTIMIZED)
		perform_bilinear_optimized(data);
	// else if (data->aa.stats.current_algo == TRILINEAR)
	// 	return ;
	// else if (data->aa.stats.current_algo == FXAA)
	// 	return ;
	// else if (data->aa.stats.current_algo == MSAA_2X)
	// 	return ;
	// else if (data->aa.stats.current_algo == TAA)
	// 	return ;
	// else if (data->aa.stats.current_algo == MSAA_4X)
	// 	return ;
	// else if (data->aa.stats.current_algo == SSAA_2X)
	// 	return ;
	mlx_put_image_to_window(data->mlx, data->win,
		data->img.img, 0, 0);
	return ;
}
