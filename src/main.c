/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:44:48 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:44:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		ft_dprintf( STDERR_FILENO, ERROR_ARGS);
		ft_dprintf(STDERR_FILENO, "Usage: %s <map.cub>\n", argv[0]);
		return (1);
	}
	if (DEBUG_MODE)
	{
		if (!init_debug())
			ft_dprintf(STDERR_FILENO, ERROR_DEBUG_INIT);
	}
	init_data(&data);
	if (parse_map(&data, argv[1]) != 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_PARSING);
		cleanup(&data);
		return (1);
	}
	return (0);
}

int	exit_handler(t_data *data)
{
	cleanup(data);
	exit(0);
	return (0);
}
