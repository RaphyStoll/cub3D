/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_ray.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:59:36 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/13 16:17:08 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/winlib/window.h"
#include "../../libs/player_move/player_move.h"
#include "types.h"
#include "cub3d.h"
#include "libft.h"
#include <stdlib.h>

void	init_ray(t_data *data)
{
	data->ray = ft_calloc(1, sizeof(t_ray));
	if (!data->ray)
		return ;
	data->ray->cam_x_l = -1.0;
	data->ray->cam_x_q1 = -0.5;
	data->ray->cam_x_q3 = 0.5;
	return ;
}
