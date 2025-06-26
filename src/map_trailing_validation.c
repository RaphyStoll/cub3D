/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_trailing_validation.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:29:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_line_for_map(char *line);
static int	process_trailing_content(char *line, int *found_map_end);
static int	is_empty_line(char *line);
static int	check_map_end_status(char *line, int *found_map_end);

int	validate_no_trailing_content(char *file_path)
{
	char	*line;
	int		found_map_end;
	int		non_empty_after_map;
	int		fd;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (1);
	found_map_end = 0;
	non_empty_after_map = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		if (process_trailing_content(line, &found_map_end))
			non_empty_after_map = 1;
		free(line);
	}
	close(fd);
	return (non_empty_after_map);
}

static int	validate_line_for_map(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && 
			line[i] != 'S' && line[i] != 'E' && line[i] != 'W' && 
			line[i] != 'D' && line[i] != '2' && line[i] != '3' && 
			line[i] != '4' && line[i] != '5' && line[i] != '6' && 
			line[i] != '7' && line[i] != '8' && line[i] != '9' && 
			line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

static int	process_trailing_content(char *line, int *found_map_end)
{
	if (!is_empty_line(line))
		return (check_map_end_status(line, found_map_end));
	return (0);
}

static int	is_empty_line(char *line)
{
	return (line[0] == '\n' || line[0] == '\0');
}

static int	check_map_end_status(char *line, int *found_map_end)
{
	if (validate_line_for_map(line))
		*found_map_end = 0;
	else if (*found_map_end)
		return (1);
	else
		*found_map_end = 1;
	return (0);
}
