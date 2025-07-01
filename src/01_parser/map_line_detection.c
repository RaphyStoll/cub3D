/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_line_detection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:31:00 by blucken           #+#    #+#             */
/*   Updated: 2025/07/01 11:30:35 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_line_chars(char *line);
static int	contains_only_map_chars(char *line);

int	is_map_line(char *line)
{
	if (!line || line[0] == '\n' || line[0] == '\0')
		return (0);
	return (contains_only_map_chars(line));
}

int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || \
			c == 'E' || c == 'W' || c == 'D' || \
			(c >= '2' && c <= '9') || c == ' ');
}

static int	check_line_chars(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (!is_valid_map_char(line[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	contains_only_map_chars(char *line)
{
	return (check_line_chars(line));
}
