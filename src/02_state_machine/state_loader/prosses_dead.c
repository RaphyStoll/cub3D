/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prosses_dead_screen.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 14:12:55 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/11 22:09:20 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	prosses_dead(t_data *data)
{
	void	*img;
	int		w;
	int		h;

	if (!data || !data->mlx || !data->win)
		return (false);
	mlx_clear_window(data->mlx, data->win);
	img = mlx_xpm_file_to_image(data->mlx, "assets/ui/death/dead.xpm", &w, &h);
	if (!img)
		return (false);
	mlx_put_image_to_window(data->mlx, data->win, img, 0, 0);
	mlx_destroy_image(data->mlx, img);
	return (true);
}
