/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 09:27:17 by blucken           #+#    #+#             */
/*   Updated: 2025/06/19 09:27:48 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "parser.h"
#include "libft.h"
#include "types.h"

int	main(int ac, char **av)
{
	t_data	*data;

	(void) ac;
	(void) av;
	if (ac != 2)
	{
		ft_printf("Usage: %s <map_file>\n", av[0]);
		return (1);
	}
	else
	{
		data = malloc(sizeof(t_data));
		if (!data)
			return (1);
		ft_memset(data, 0, sizeof(t_data));
		if (parser(av[1], data))
			ft_printf("Parsing successful\n");
		else
			ft_printf("Parsing failed\n");
		if (data->map)
			free(data->map);
		free(data);
		return (0);
	}
}
