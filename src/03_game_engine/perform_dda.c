#include "../../includes/types.h"

void	perform_dda(t_ray *ray, char **grid)
{
	while (ray->hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (grid[ray->map_y][ray->map_x] > 0)
			ray->hit = 1;
	}
}