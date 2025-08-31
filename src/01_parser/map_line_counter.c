/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_line_counter.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:03:48 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 17:03:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	count_map_lines(int fd, char *line)
{
	int	count;

	count = 0;
	while (line)
	{
		safe_free((void **)&line);
		line = get_next_line(fd);
		count++;
	}
	safe_free((void **)&line);
	return (count);
}
