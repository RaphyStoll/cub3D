/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:57:14 by blucken           #+#    #+#             */
/*   Updated: 2025/09/06 14:39:43 by raphalme         ###   ########.fr       */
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
	if (parse_sound(&data, argv[1]) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_SOUND_PARSING), cleanup(&data),
			1);
	//mlx_mouse_hide();
	data.state = MENU;
	state_machine(&data);
	if (!DEBUG_PARSER)
		key_hook(&data);
	else
		cleanup(&data);
	return (0);
}
