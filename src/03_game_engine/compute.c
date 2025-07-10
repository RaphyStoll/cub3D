#include "types.h"
#include "cub3d.h"

int compute_line_height(double perp_dist, int screen_height)
{
    if (perp_dist <= 0.0)
        return screen_height;
    return (int)(screen_height / perp_dist);
}

double compute_perp_dist(t_ray *ray, t_player *player)
{
    double perp_dist;
    if (ray->side == 0)
        perp_dist = (ray->map_x - player->pos_x + (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
    else
        perp_dist = (ray->map_y - player->pos_y + (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
    ray->perp_wall_dist = perp_dist;
    return perp_dist;
}

void compute_draw_limits(int line_height, int screen_height, int *draw_start, int *draw_end)
{
    *draw_start = -line_height / 2 + screen_height / 2;
    if (*draw_start < 0)
        *draw_start = 0;
    *draw_end = line_height / 2 + screen_height / 2;
    if (*draw_end >= screen_height)
        *draw_end = screen_height - 1;
}
