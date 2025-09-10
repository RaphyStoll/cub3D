/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:57:14 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 13:45:55 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
		return (ft_dprintf(STDERR_FILENO, ERROR_ARGS), 1);
	init_debug();
	init_data(&data);
	if (parse_map(&data, argv[1]) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_PARSING), cleanup(&data),
			1);
	//game_start_intro_music(&data);
	mlx_mouse_hide(data.mlx, data.win);
	if (!DEBUG_PARSER)
		key_hook(&data);
	else
		cleanup(&data);
	return (0);
}
