/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   skip_line_config.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:59:26 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 16:59:45 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_config_line(char *line);
static int	has_map_characters(char *line);

int	skip_line_config(char *line, int *map_started)
{
	if (*map_started)
		return (0);
	if (is_config_line(line))
		return (1);
	if (has_map_characters(line))
		return (*map_started = 1, 0);
	return (1);
}

static int	is_config_line(char *line)
{
	char	*trimmed;

	trimmed = line;
	while (*trimmed == ' ' || *trimmed == '\t')
		trimmed++;
	if (ft_strncmp(trimmed, "NO ", 3) == 0
		|| ft_strncmp(trimmed, "SO ", 3) == 0
		|| ft_strncmp(trimmed, "WE ", 3) == 0
		|| ft_strncmp(trimmed, "EA ", 3) == 0
		|| ft_strncmp(trimmed, "F ", 2) == 0
		|| ft_strncmp(trimmed, "C ", 2) == 0
		|| ft_strncmp(trimmed, "D ", 2) == 0
		|| (trimmed[0] >= '2' && trimmed[0] <= '9' && trimmed[1] == ' '))
		return (1);
	return (0);
}

static int	has_map_characters(char *line)
{
	int	k;

	k = 0;
	while (line[k] && line[k] != '\n')
	{
		if (line[k] == '1' || line[k] == '0' || line[k] == 'N'
			|| line[k] == 'S' || line[k] == 'E' || line[k] == 'W'
			|| line[k] == 'D' || (line[k] >= '2' && line[k] <= '9'))
			return (1);
		else if (line[k] != ' ' && line[k] != '\t')
			break ;
		k++;
	}
	return (0);
}
