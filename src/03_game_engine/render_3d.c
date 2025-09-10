/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:32:00 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 17:01:47 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../libs/player_move/player_move.h"
#include "types.h"
#include "keycodes.h"
#include "cub3d.h"
#include "libft.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

bool	render_3d(t_data *data)
{
	if (data->keys.j || fps_locker())
	{
		clear_image(data);
		if (data->death.state == GAME_OVER)
			return (print_game_over(data), true);
		if (!set(&data->ray, init_ray(data)))
			return (false);
		move_player(data);
		gameplay_events(data);
		draw_floor_and_ceiling(data);
		render_walls_mt(data);
		enemy_ai_update_all(data);
		draw_all_entities(data);
		death(data);
		//apply_blur(data);
		draw_minimap(data);
		aa_switch(data);
		draw_fps_counter(data);
		safe_free((void **)&data->ray);
	}
	return (true);
}


