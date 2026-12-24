/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_3d.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:32:00 by blucken           #+#    #+#             */
/*   Updated: 2025/11/24 17:59:18 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	clear_image(t_data *data);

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
		update_goal(data);
		if (data->state == WON)
			return (safe_free((void **)&data->ray), state_machine(data));
		gameplay_events(data);
		draw_floor_and_ceiling(data);
		render_walls_mt(data);
		enemy_ai_update_all(data);
		draw_all_entities(data);
		death(data);
		apply_blur(data);
		draw_minimap(data);
		draw_goal(data);
		aa_switch(data);
		draw_tab_options(data);
		safe_free((void **)&data->ray);
	}
	return (true);
}

static void	clear_image(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->img.height)
	{
		x = 0;
		while (x < data->img.width)
		{
			put_pixel(&data->img, x, y, 0x000000);
			x++;
		}
		y++;
	}
}
