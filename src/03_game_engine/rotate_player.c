/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_player.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 00:47:36 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/03 00:48:02 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include <math.h>

void	rotate_player(t_movectx *ctx, double angle)
{
	ctx->player->dir_x += angle;
	if (ctx->player->dir_x < 0)
		ctx->player->dir_x += 2 * M_PI;
	if (ctx->player->dir_x >= 2 * M_PI)
		ctx->player->dir_x -= 2 * M_PI;
}