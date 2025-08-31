/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:23:09 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:23:09 by blucken          ###   ########.fr       */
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
	mlx_mouse_hide();
	if (!DEBUG_PARSER)
		key_hook(&data);
	return (0);
}
