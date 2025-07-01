/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_file_validation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:23:02 by blucken           #+#    #+#             */
/*   Updated: 2025/07/01 11:23:08 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_line_order(char *line, int *found_map_start, int *config_after_map);
static int	process_file_line(char *line, int *found_map_start, int *config_after_map);
static int	check_map_line_validity(char *line);
static int	is_config_line_type(char *line);

int	validate_file_content_order(char *file_path)
{
	char	*line;
	int		found_map_start;
	int		config_after_map;
	int		fd;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (1);
	found_map_start = 0;
	config_after_map = 0;
	while ((set (&line, get_next_line(fd))))
	{
		if (process_file_line(line, &found_map_start, &config_after_map))
		{
			safe_free((void **)&line);
			continue ;
		}
		safe_free((void **)&line);
	}
	close(fd);
	return (config_after_map);
}

static int	check_line_order(char *line, int *found_map_start, \
	int *config_after_map)
{
	if (check_map_line_validity(line) && !is_config_line_type(line))
		*found_map_start = 1;
	else if (is_config_line_type(line) && *found_map_start)
		*config_after_map = 1;
	return (0);
}

static int	process_file_line(char *line, int *found_map_start, \
	int *config_after_map)
{
	if (is_empty_line(line))
		return (1);
	check_line_order(line, found_map_start, config_after_map);
	return (0);
}

static int	is_config_line_type(char *line)
{
	if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0 || \
		ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0 || \
		ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "C ", 2) == 0 || \
		ft_strncmp(line, "D ", 2) == 0 || \
		(line[0] >= '2' && line[0] <= '9' && line[1] == ' '))
		return (1);
	return (0);
}

static int	check_map_line_validity(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && \
			line[i] != 'S' && line[i] != 'E' && line[i] != 'W' && \
			line[i] != 'D' && line[i] != '2' && line[i] != '3' && \
			line[i] != '4' && line[i] != '5' && line[i] != '6' && \
			line[i] != '7' && line[i] != '8' && line[i] != '9' && \
			line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}
