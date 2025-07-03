/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:44:48 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 20:29:27 by raphalme         ###   ########.fr       */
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
	{
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_PARSING), cleanup(&data),
			1);
	}
	if (rendering(&data))
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_RENDERING);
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
