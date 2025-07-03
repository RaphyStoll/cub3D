/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/07/03 18:46:28 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player_move.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

t_movectx	*init_movectx(void)
{
	t_movectx	*move;

	move = malloc(sizeof(t_movectx));
	if (!move)
		return (NULL);
	move->grid = NULL;
	move->player = NULL;
	move->speed = 0.0;
	return (move);
}

void	move_forward(t_movectx *ctx)
{
	double	new_x;
	double	new_y;
	double	new_x;
	double	new_y;

	new_x = ctx->player->pos_x + cos(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y + sin(ctx->player->dir_x) * ctx->speed;
	new_x = ctx->player->pos_x + cos(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y + sin(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	move_backward(t_movectx *ctx)
{
	double	new_x;
	double	new_y;
	double	new_x;
	double	new_y;

	new_x = ctx->player->pos_x - cos(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y - sin(ctx->player->dir_x) * ctx->speed;
	new_x = ctx->player->pos_x - cos(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y - sin(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	move_right(t_movectx *ctx)
{
	double	new_x;
	double	new_y;
	double	new_x;
	double	new_y;

	new_x = ctx->player->pos_x - sin(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y + cos(ctx->player->dir_x) * ctx->speed;
	new_x = ctx->player->pos_x - sin(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y + cos(ctx->player->dir_x) * ctx->speed;
	if (ctx->grid[(int)new_y][(int)new_x] != '1')
	{
		ctx->player->pos_x = new_x;
		ctx->player->pos_y = new_y;
	}
}

void	move_left(t_movectx *ctx)
{
	double	new_x;
	double	new_y;
	double	new_x;
	double	new_y;

	new_x = ctx->player->pos_x + sin(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y - cos(ctx->player->dir_x) * ctx->speed;
	new_x = ctx->player->pos_x + sin(ctx->player->dir_x) * ctx->speed;
	new_y = ctx->player->pos_y - cos(ctx->player->dir_x) * ctx->speed;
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