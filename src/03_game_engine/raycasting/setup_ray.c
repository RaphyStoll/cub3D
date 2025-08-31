/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_ray.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 14:41:34 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:14:24 by blucken          ###   ########.fr       */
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

static void	compute_ray_dir(t_ray *ray, const t_player *player, double cam_x);

void	setup_ray(t_ray *ray, const t_data *data, double cam_x)
{
	compute_ray_dir(ray, &data->player, cam_x);
	ray->ray_start_x = data->player.pos_x;
	ray->ray_start_y = data->player.pos_y;
	init_dda(ray, &data->player);
	ray->reflection_count = 0;
	ray->hit_type = '0';
	ray->final_wall_type = '0';
	ray->total_dist = 0.0;
	ray->first_occluder_dist = 0.0;
}

static void	compute_ray_dir(t_ray *ray, const t_player *player, double cam_x)
{
	ray->camera_x = cam_x;
	ray->ray_dir_x = player->dir_x + player->plane_x * cam_x;
	ray->ray_dir_y = player->dir_y + player->plane_y * cam_x;
}
