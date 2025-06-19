/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 11:33:56 by blucken           #+#    #+#             */
/*   Updated: 2025/06/19 11:35:03 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "parser.h"
#include "libft.h"
#include "ft_debug.h"
#include <fcntl.h>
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
	fd = open(map_path, O_RDONLY);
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
	char *line;
	printf_debug("=== READ FILE ===\n");
	while((line = get_next_line(fd)))
	{
		printf_debug("%s\n", line);
	}
	close(fd);
	return (true);
}
