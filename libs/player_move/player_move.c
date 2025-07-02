/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 00:21:17 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/03 01:01:34 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player_move.h"
#include <math.h>



void	move_forward(t_movectx *ctx)
{
	double new_x = ctx->player->pos_x + cos(ctx->player->dir_x) * ctx->speed;
	double new_y = ctx->player->pos_y + sin(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	move_backward(t_movectx *ctx)
{
	double new_x = ctx->player->pos_x - cos(ctx->player->dir_x) * ctx->speed;
	double new_y = ctx->player->pos_y - sin(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	move_left(t_movectx *ctx)
{
	double new_x = ctx->player->pos_x - sin(ctx->player->dir_x) * ctx->speed;
	double new_y = ctx->player->pos_y + cos(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	move_right(t_movectx *ctx)
{
	double new_x = ctx->player->pos_x + sin(ctx->player->dir_x) * ctx->speed;
	double new_y = ctx->player->pos_y - cos(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	rotate_player(t_movectx *ctx, double angle)
{
	ctx->player->dir_x += angle;
	if (ctx->player->dir_x < 0)
		ctx->player->dir_x += 2 * M_PI;
	if (ctx->player->dir_x >= 2 * M_PI)
		ctx->player->dir_x -= 2 * M_PI;
}