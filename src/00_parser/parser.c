/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 10:33:21 by blucken           #+#    #+#             */
/*   Updated: 2025/06/19 11:11:46 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "parser.h"
#include "libft.h"

#include <error.h>
#include <unistd.h>
#include <stdio.h>

bool	parser(char *map_path, t_data *data)
{
	int	fd;
	char buf[2];

	(void) map_path;
	(void) *data;

	if (ft_strncmp(map_path + ft_strlen(map_path) - 4, ".cub", 4))
	{
		perror("Error:");
		ft_printf("Error: map file should be in .cub\n");
		return (false);
	}
	fd = open(map_path, O_RDONLY) == -1;
	if (fd == -1)
	{
		perror("Error:");
		ft_printf("Error: map file \"%s\"cant open\n", map_path);
		return (false);
	}
	if (read(fd, buf,1) == -1)
	{
		perror("Error :");
		ft_printf("Error: is a dir\n");
		return (false);
	}
	return (true);
}
