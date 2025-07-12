/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_ray.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:23:42 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 20:23:05 by raphaelferr      ###   ########.fr       */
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
	init_dda(ray, &data->player);
}

static void	compute_ray_dir(t_ray *ray, const t_player *player, double cam_x)
{
	ray->camera_x = cam_x;
	ray->ray_dir_x = player->dir_x + player->plane_x * cam_x;
	ray->ray_dir_y = player->dir_y + player->plane_y * cam_x;
}
