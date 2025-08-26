/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_ai.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:54:22 by blucken           #+#    #+#             */
/*   Updated: 2025/08/26 18:54:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Small queue for BFS


static int is_in_bounds(t_data *data, int x, int y)
{
    return (x >= 0 && y >= 0 && y < data->map.height
        && data->map.grid[y] && x < (int)ft_strlen(data->map.grid[y]));
}

int is_walkable_for_enemy(t_data *data, int x, int y)
{
    if (!is_in_bounds(data, x, y))
        return 0;
    char c = data->map.grid[y][x];
    if (c == '1')
        return 0;
    if (c == 'D')
        return is_door_passable(data, x, y);
    return 1; // 0=empty, others like sprites treated as passable currently
}

// BFS from source to target; returns next step towards target.
int enemy_find_next_step(t_data *data, int sx, int sy, int tx, int ty,
                         int *out_nx, int *out_ny)
{
    // Early exits
    if (!is_in_bounds(data, sx, sy) || !is_in_bounds(data, tx, ty))
        return 0;
    if (sx == tx && sy == ty)
    {   // already there; no move
        *out_nx = sx; *out_ny = sy; return 1;
    }

    // Dimensions
    int H = data->map.height;
    int W = data->map.width;

    // Allocate visited and parent arrays on stack cautiously (bounded by map)
    // Fallback to minimal dynamic allocations if too large could be added later.
    int maxN = W * H;
    if (maxN <= 0 || maxN > 20000) // safety guard against huge maps
        return 0;

    // Use simple arrays indexed by y*W + x; treat out-of-line lengths via bounds checks
    unsigned char *visited = (unsigned char *)safe_malloc(maxN, data);
    int *parent = (int *)safe_malloc(sizeof(int) * maxN, data);
    if (!visited || !parent)
        return 0;
    ft_memset(visited, 0, maxN);
    for (int i = 0; i < maxN; ++i) parent[i] = -1;

    // Queue
    t_qnode *q = (t_qnode *)safe_malloc(sizeof(t_qnode) * maxN, data);
    int qh = 0, qt = 0;

    // Push start if walkable
    if (!is_walkable_for_enemy(data, sx, sy))
        goto cleanup_fail;
    q[qt++] = (t_qnode){sx, sy};
    visited[sy*W + sx] = 1;

    int found = 0;
    const int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    while (qh < qt)
    {
        t_qnode n = q[qh++];
        if (n.x == tx && n.y == ty) { found = 1; break; }
        for (int d=0; d<4; ++d)
        {
            int nx = n.x + dirs[d][0];
            int ny = n.y + dirs[d][1];
            if (!is_in_bounds(data, nx, ny)) continue;
            int idx = ny*W + nx;
            if (visited[idx]) continue;
            if (!is_walkable_for_enemy(data, nx, ny)) continue;
            visited[idx] = 1;
            parent[idx] = n.y*W + n.x;
            q[qt++] = (t_qnode){nx, ny};
        }
    }

    if (!found)
        goto cleanup_fail;

    // Reconstruct path from target back to start, then take the first step
    int cur = ty*W + tx;
    int prev = -1;
    while (cur != (sy*W + sx))
    {
        prev = cur;
        cur = parent[cur];
        if (cur < 0) break;
    }
    if (prev < 0)
        goto cleanup_fail;
    *out_nx = prev % W;
    *out_ny = prev / W;

    free(q);
    free(parent);
    free(visited);
    return 1;

cleanup_fail:
    if (q) free(q);
    if (parent) free(parent);
    if (visited) free(visited);
    return 0;
}

static void enemy_move_towards_cell(t_data *data, t_enemy *e, int nx, int ny)
{
    // Convert target cell center to world
    double tx = nx + 0.5;
    double ty = ny + 0.5;
    double dx = tx - e->pos_x;
    double dy = ty - e->pos_y;
    double dist = sqrt(dx*dx + dy*dy);
    if (dist < 1e-6)
        return;
    double step = fmin(0.05, dist); // enemy speed per frame
    double new_x = e->pos_x + (dx/dist) * step;
    double new_y = e->pos_y + (dy/dist) * step;
    // Basic collision guard: reuse player collision, but with map-only check
    if (is_valid_position(data, new_x, e->pos_y))
        e->pos_x = new_x;
    if (is_valid_position(data, e->pos_x, new_y))
        e->pos_y = new_y;
}

void enemy_ai_update_one(t_data *data, t_enemy *enemy)
{
    if (!enemy || !enemy->is_active)
        return;
    int sx = (int)floor(enemy->pos_x);
    int sy = (int)floor(enemy->pos_y);
    int tx = (int)floor(data->player.pos_x);
    int ty = (int)floor(data->player.pos_y);

    // Simple LOS preference: if direct adjacent, move directly
    if (sx == tx && sy == ty)
        return;

    int nx, ny;
    if (enemy_find_next_step(data, sx, sy, tx, ty, &nx, &ny))
    {
        enemy_move_towards_cell(data, enemy, nx, ny);
    }
    else
    {
        // Fallback: try to move directly toward player with collision checks
        double dx = (tx + 0.5) - enemy->pos_x;
        double dy = (ty + 0.5) - enemy->pos_y;
        double dist = sqrt(dx*dx + dy*dy);
        if (dist > 1e-6)
        {
            double step = fmin(0.05, dist);
            double try_x = enemy->pos_x + (dx/dist) * step;
            double try_y = enemy->pos_y + (dy/dist) * step;
            if (is_valid_position(data, try_x, enemy->pos_y))
                enemy->pos_x = try_x;
            if (is_valid_position(data, enemy->pos_x, try_y))
                enemy->pos_y = try_y;
        }
    }
}

void enemy_ai_update_all(t_data *data)
{
    for (int i = 0; i < data->enemy_count; ++i)
        enemy_ai_update_one(data, &data->enemies[i]);
}
