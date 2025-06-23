/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 13:35:30 by blucken           #+#    #+#             */
/*   Updated: 2025/06/23 13:38:30 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "parser.h"
#include "libft.h"
#include "types.h"
#include "ft_debug.h"

int	main(int ac, char **av)
{
	t_data	*data;

	init_debug();
	printf_debug("Start of parsing\n");
	data = NULL;
	if (ac != 2)
	{
		ft_printf("Usage: %s <map_file>\n", av[0]);
		return (1);
	}
	else
	{
		if (!set(&data, malloc(sizeof(t_data))))
			return (1);
		ft_memset(data, 0, sizeof(t_data));
		if (parser(av[1], data))
			ft_printf("Parsing successful\n");
		else
			ft_printf("Parsing failed\n");
		if (data->map)
			free(data->map);
		free(data);
		close_debug_fd();
		return (0);
	}
}
