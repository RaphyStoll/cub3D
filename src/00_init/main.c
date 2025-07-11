/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 23:00:37 by blucken           #+#    #+#             */
/*   Updated: 2025/07/11 12:45:14 by raphaelferr      ###   ########.fr       */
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
	/*if (!DEBUG_PARSER &&rendering(&data))
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_RENDERING), cleanup(&data),
			1);*/
	if (!DEBUG_PARSER)
		key_hook(&data);
	return (0);
}
