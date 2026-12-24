/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:48:23 by blucken           #+#    #+#             */
/*   Updated: 2025/11/25 15:38:14 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	cleanup(t_data *data)
{
	if (data->z_buffer)
		safe_free((void **)&data->z_buffer);
	cleanup_ray(data);
	cleanup_aa(data);
	cleanup_map(data);
	cleanup_minimap(data);
	cleanup_blur_filter(data);
	game_audio_cleanup(data);
	cleanup_blur_lookup(data);
	cleanup_menu(data);
	cleanup_mlx(data);
	if (DEBUG_MODE)
		close_debug_fd();
	printf_debug("Cleanup complete\n");
}
