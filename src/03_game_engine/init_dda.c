/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dda.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:23:30 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 20:24:06 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/winlib/window.h"
#include "../../libs/player_move/player_move.h"
#include "../../includes/types.h"
#include "../../includes/keycodes.h"
#include "../../includes/types.h"
#include "libft.h"
#include "cub3d.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static void	compute_x_distances(t_ray *ray, const t_player *player);
static void	compute_y_distances(t_ray *ray, const t_player *player);

/**
 * @brief Computes the initial values for the DDA
 * (Digital Differential Analyzer) algorithm.
 *
 * @param ray The ray structure containing ray information
 * @param player The player structure containing player information
 * @return void
 */
void	init_dda(t_ray *ray, const t_player *player)
{
	ray->map_x = (int)player->pos_x;
	ray->map_y = (int)player->pos_y;
	ray->hit = 0;
	ray->side = 0;
	ray->delta_dist_x = fabs(1.0 / ray->ray_dir_x);
	ray->delta_dist_y = fabs(1.0 / ray->ray_dir_y);
	compute_x_distances(ray, player);
	compute_y_distances(ray, player);
}

static void	compute_x_distances(t_ray *ray, const t_player *player)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (player->pos_x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - player->pos_x)
			* ray->delta_dist_x;
	}
}

static void	compute_y_distances(t_ray *ray, const t_player *player)
{
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (player->pos_y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - player->pos_y)
			* ray->delta_dist_y;
	}
}
