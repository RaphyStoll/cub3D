/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_2d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/07/03 18:46:40 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render_2d.h"
#include <math.h>
#include <stdlib.h>

#if defined(__APPLE__)
# include "../../minilibx_opengl/mlx.h"
#elif defined(__linux__)
# include "../../minilibx-linux/mlx.h"
#else
# error "Unsupported platform: Only macOS and Linux are supported"
#endif

#ifndef RADIUS
# define RADIUS 8
#endif

#ifndef VIEW_LENGTH
# define VIEW_LENGTH 20
# define VIEW_LENGTH 30
#endif

t_render2d	*init_render(void) t_render2d *init_render(void)
{
	t_render2d	*ctx;
	t_render2d	*ctx;

	ctx = malloc(sizeof(t_render2d));
	if (!ctx)
		return (NULL);
	return (NULL);
	ctx->mlx = NULL;
	ctx->win = NULL;
	ctx->player = NULL;
	ctx->grid = NULL;
	return (ctx);
	return (ctx);
}

void	draw_square(t_render2d *ctx, int x, int y, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < TILE_SIZE)
	{
		j = 0;
		while (j < TILE_SIZE)
		{
			mlx_pixel_put(ctx->mlx, ctx->win, x + i, y + j, color);
			mlx_pixel_put(ctx->mlx, ctx->win, x + i, y + j, color);
			j++;
		}
		i++;
	}
}

void	draw_map_2d(t_render2d *ctx)
{
	int	x;
	int	y;

	y = 0;
	while (ctx->grid[y])
	{
		x = 0;
		while (ctx->grid[y][x])
		{
			if (ctx->grid[y][x] == '1')
				draw_square(ctx, x * TILE_SIZE, y * TILE_SIZE, COLOR_WALL);
			else
				draw_square(ctx, x * TILE_SIZE, y * TILE_SIZE, COLOR_EMPTY);
			x++;
		}
		y++;
	}
}

void	draw_player(t_render2d *ctx)
{
	int	px;
	int	py;
	int	x;
	int	y;
	int	radius;

	px = ctx->player->pos_x * TILE_SIZE;
	py = ctx->player->pos_y * TILE_SIZE;
	radius = RADIUS;
	y = -radius;
	while (y <= radius)
	{
		x = -radius;
		while (x <= radius)
		{
			if (x * x + y * y <= radius * radius)
				mlx_pixel_put(ctx->mlx, ctx->win, px + x, py + y, COLOR_PLAYER);
			mlx_pixel_put(ctx->mlx, ctx->win, px + x, py + y, COLOR_PLAYER);
			x++;
		}
		y++;
	}
}

void	draw_direction(t_render2d *ctx)
{
	int	px;
	int	py;
	int	dx;
	int	dy;
	int	i;
	int	x;
	int	y;

	px = ctx->player->pos_x * TILE_SIZE;
	py = ctx->player->pos_y * TILE_SIZE;
	dx = cos(ctx->player->dir_x) * VIEW_LENGTH;
	dy = sin(ctx->player->dir_x) * VIEW_LENGTH;
	dy = sin(ctx->player->dir_x) * VIEW_LENGTH;
	i = 0;
	while (i < VIEW_LENGTH)
	{
		x = px + dx * i / VIEW_LENGTH;
		y = py + dy * i / VIEW_LENGTH;
		mlx_pixel_put(ctx->mlx, ctx->win, x, y, COLOR_DIR);
		i++;
	}
}
