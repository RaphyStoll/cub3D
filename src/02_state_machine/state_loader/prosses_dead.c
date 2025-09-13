/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_dead.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 14:12:55 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 17:27:19 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define YOUAREDEAD "assets/hospital/youaredead.xpm"

bool	prosses_dead(t_data *data)
{
	void	*img;
	int		w;
	int		h;

	if (!data || !data->mlx || !data->win)
		return (false);
	if (data->player_is_dead == false)
	{
		data->player_is_dead = true;
		mlx_clear_window(data->mlx, data->win);
		img = mlx_xpm_file_to_image(data->mlx, YOUAREDEAD, &w, &h);
		if (!img)
			return (false);
		mlx_put_image_to_window(data->mlx, data->win, img, 0, 0);
		sound_play_one_shot(data, (t_sound_one_shot_args){
			.buffer_id = data->sounds.game_over,
			.volume = VOLUME_GAME_OVER,
			.is_3d = false,
			.out_src = NULL});
		mlx_destroy_image(data->mlx, img);
		return (true);
	}
	return (false);
}
