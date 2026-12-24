/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:57:14 by blucken           #+#    #+#             */
/*   Updated: 2025/11/26 14:07:59 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 2)
		return (ft_dprintf(STDERR_FILENO, ERROR_ARGS), 1);
	init_debug();
	init_data(&data);
	data.map_paths = argv + 1;
	data.map_count = argc - 1;
	if (parse_map(&data, argv[1]) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_PARSING), cleanup(&data),
			1);
	if (parse_sound(&data) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_SOUND_PARSING), cleanup(&data),
			1);
	init_goal(&data);
	mlx_hook(data.win, 17, 0, exit_handler, &data);
#ifdef __EMSCRIPTEN__
	mlx_hook(data.win, 6, 1L << 6, handle_mouse_move, &data);
#endif
	// mlx_hook(data.win, 6, 1L << 6, handle_mouse_move, &data);
	// mlx_mouse_hook(data.win, handle_mouse_button, &data);
	// mouse_hide(data.mlx, data.win);
	// move_mouse_to_center(data.mlx, data.win, WIN_WIDTH, WIN_HEIGHT);
	if (!state_machine(&data))
		return (false);
	return (0);
}
