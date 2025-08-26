/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_pathfinding.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 19:31:26 by blucken           #+#    #+#             */
/*   Updated: 2025/08/26 19:31:39 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int			push_start(t_path_req *r, t_bfs_ctx *c);
int			in_bounds(t_data *data, int x, int y);
int			alloc_bfs_buffers(t_data *data, t_bfs_ctx *c);
void		cleanup_ctx(t_bfs_ctx *c);

/* helpers provided by enemy_path_utils.c */

static int	reconstruct_path(t_path_req *r, int *parent)
{
	int	w;
	int	cur;
	int	prev;

	w = r->data->map.width;
	cur = r->ty * w + r->tx;
	prev = -1;
	while (cur != (r->sy * w + r->sx))
	{
		prev = cur;
		cur = parent[cur];
		if (cur < 0)
			break ;
	}
	if (prev < 0)
		return (1);
	r->nx = prev % w;
	r->ny = prev / w;
	return (0);
}

static void	process_dir(t_path_req *r, t_bfs_ctx *c, t_qnode *n, int d)
{
	int			nx;
	int			ny;
	int			idx;
	const int	dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

	nx = n->x + dirs[d][0];
	ny = n->y + dirs[d][1];
	if (in_bounds(r->data, nx, ny))
	{
		idx = ny * c->w + nx;
		if (!c->visited[idx] && is_walkable_for_enemy(r->data, nx, ny))
		{
			c->visited[idx] = 1;
			c->parent[idx] = n->y * c->w + n->x;
			c->q[c->qt].x = nx;
			c->q[c->qt].y = ny;
			c->qt++;
		}
	}
}

static void	bfs_loop(t_path_req *r, t_bfs_ctx *c)
{
	int		d;
	t_qnode	n;

	c->found = 0;
	while (c->qh < c->qt)
	{
		n = c->q[c->qh];
		c->qh++;
		if (n.x == r->tx && n.y == r->ty)
		{
			c->found = 1;
			break ;
		}
		d = 0;
		while (d < 4)
		{
			process_dir(r, c, &n, d);
			d++;
		}
	}
}

static int	init_ctx(t_path_req *r, t_bfs_ctx *c)
{
	if (!in_bounds(r->data, r->sx, r->sy)
		|| !in_bounds(r->data, r->tx, r->ty))
		return (0);
	if (r->sx == r->tx && r->sy == r->ty)
	{
		r->nx = r->sx;
		r->ny = r->sy;
		return (1);
	}
	c->w = r->data->map.width;
	c->h = r->data->map.height;
	c->maxn = c->w * c->h;
	if (c->maxn <= 0 || c->maxn > 20000)
		return (0);
	if (alloc_bfs_buffers(r->data, c))
		return (0);
	c->qh = 0;
	c->qt = 0;
	if (push_start(r, c))
		return (cleanup_ctx(c), 0);
	return (2);
}

int	enemy_find_next_step_struct(t_path_req *r)
{
	t_bfs_ctx	c;
	int			ret;

	ret = init_ctx(r, &c);
	if (ret != 2)
		return (ret);
	bfs_loop(r, &c);
	if (!c.found)
		return (cleanup_ctx(&c), 0);
	if (reconstruct_path(r, c.parent))
		return (cleanup_ctx(&c), 0);
	cleanup_ctx(&c);
	return (1);
}
