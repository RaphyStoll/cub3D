/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_config_content_validation.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 20:18:11 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 20:18:12 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_valid_map_line_chars(char *line);
static int	is_config_redefinition(char *line);
static int	process_content_line(char *line, int *found_map);
static int	handle_empty_content_line(char *line);

int	validate_no_content_after_map_config(int fd)
{
	char	*line;
	int		found_map;

	found_map = 0;
	while ((set(&line, get_next_line(fd))))
	{
		if (handle_empty_content_line(line))
		{
			safe_free((void **)&line);
			continue ;
		}
		if (process_content_line(line, &found_map))
			return (safe_free((void **)&line), 1);
		safe_free((void **)&line);
	}
	return (0);
}

static int	is_valid_map_line_chars(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != 'N'
			&& line[i] != 'S' && line[i] != 'E' && line[i] != 'W'
			&& line[i] != 'D' && line[i] != '2' && line[i] != '3'
			&& line[i] != '4' && line[i] != '5' && line[i] != '6'
			&& line[i] != '7' && line[i] != '8' && line[i] != '9'
			&& line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

static int	is_config_redefinition(char *line)
{
	if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0
		|| ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0
		|| ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "C ", 2) == 0)
		return (1);
	return (0);
}

static int	process_content_line(char *line, int *found_map)
{
	if (is_valid_map_line_chars(line))
	{
		*found_map = 1;
		return (0);
	}
	if (*found_map && is_config_redefinition(line))
		return (1);
	return (0);
}

static int	handle_empty_content_line(char *line)
{
	return (line[0] == '\n' || line[0] == '\0');
}
