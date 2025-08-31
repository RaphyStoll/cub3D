/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_no_content_after_map.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:02:07 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 17:02:15 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_line_content(char *line);

int	validate_no_content_after_map(int fd)
{
	char	*line;
	int		line_num;

	line_num = 0;
	while ((set(&line, get_next_line(fd))))
	{
		line_num++;
		if (line[0] == '\n' || line[0] == '\0')
		{
			safe_free((void **)&line);
			continue ;
		}
		if (check_line_content(line))
		{
			ft_dprintf(STDERR_FILENO, ERROR_INVALID_CONTENT, line_num, line);
			return (safe_free((void **)&line), close(fd), -1);
		}
		safe_free((void **)&line);
	}
	return (safe_free((void **)&line), close(fd), 0);
}

static int	check_line_content(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != ' ' && line[i] != '\t')
			return (1);
		i++;
	}
	return (0);
}
