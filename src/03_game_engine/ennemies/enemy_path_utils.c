/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_path_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 19:30:32 by blucken           #+#    #+#             */
/*   Updated: 2025/08/27 14:27:44 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	in_bounds(t_data *data, int x, int y)
{
	if (x < 0 || y < 0)
		return (0);
	if (y >= data->map.height)
		return (0);
	if (!data->map.grid[y])
		return (0);
	if (x >= (int)ft_strlen(data->map.grid[y]))
		return (0);
	return (1);
}

int	alloc_bfs_buffers(t_data *data, t_bfs_ctx *c)
{
	c->visited = (unsigned char *)safe_malloc(c->maxn, data);
	c->parent = (int *)safe_malloc(sizeof(int) * c->maxn, data);
	c->q = (t_qnode *)safe_malloc(sizeof(t_qnode) * c->maxn, data);
	if (!c->visited || !c->parent || !c->q)
		return (1);
	ft_memset(c->visited, 0, c->maxn);
	return (0);
}

void	cleanup_ctx(t_bfs_ctx *c)
{
	if (c->q)
		free(c->q);
	if (c->parent)
		free(c->parent);
	if (c->visited)
		free(c->visited);
}

int	push_start(t_path_req *r, t_bfs_ctx *c)
{
	if (!is_walkable_for_enemy(r->data, r->sx, r->sy))
		return (1);
	c->q[c->qt].x = r->sx;
	c->q[c->qt].y = r->sy;
	c->qt++;
	c->visited[r->sy * c->w + r->sx] = 1;
	return (0);
}
