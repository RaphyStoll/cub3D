/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_right.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:19:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 18:19:24 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player_move.h"
#include <math.h>

void	move_right(t_movectx *ctx)
{
	double	new_x;
	double	new_y;

	new_x = ctx->player->pos_x - sin(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y + cos(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}
