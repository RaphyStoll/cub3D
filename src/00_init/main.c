/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
<<<<<<< HEAD
/*   Created: 2025/08/27 17:26:44 by blucken           #+#    #+#             */
/*   Updated: 2025/08/27 17:26:46 by blucken          ###   ########.fr       */
=======
/*   Created: 2025/07/13 16:44:07 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 13:26:32 by raphalme         ###   ########.fr       */
>>>>>>> main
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
<<<<<<< HEAD
=======
	restore_map_after_flood_fill(&data);
>>>>>>> main
	//game_start_intro_music(&data);
	if (!DEBUG_PARSER)
		key_hook(&data);
	return (0);
}
