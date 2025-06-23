/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:44:37 by blucken           #+#    #+#             */
/*   Updated: 2025/06/23 14:44:59 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "ft_debug.h"
#include <stdlib.h>
#include <unistd.h>

int	is_map_line(char *line)
{
	int	i;
	int	has_valid_char;

	if (!line || ft_str_only_spaces(line))
		return (0);
	i = 0;
	has_valid_char = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '0' && line[i] != '1' && \
			line[i] != 'N' && line[i] != 'S' && line[i] != 'E' && \
			line[i] != 'W')
			return (0);
		if (line[i] == '0' || line[i] == '1' || line[i] == 'N' ||
			line[i] == 'S' || line[i] == 'E' || line[i] == 'W')
			has_valid_char = 1;
		i++;
	}
	return (has_valid_char);
}

int	parse_texture_path(char *line, char **texture_path)
{
	char	*trimmed;

	if (!line)
		return (0);
	trimmed = ft_strip(line);
	if (!trimmed)
		return (0);
	if (*texture_path)
	{
		print_debug("Duplicate texture path\n");
		free(trimmed);
		return (0);
	}
	*texture_path = trimmed;
	printf_debug("Parsed texture path: %s\n", trimmed);
	return (1);
}

static int	validate_color_values(char **parts)
{
	int	r;
	int	g;
	int	b;

	if (!ft_is_int_str(parts[0]) || !ft_is_int_str(parts[1]) || \
		!ft_is_int_str(parts[2]))
	{
		printf_debug("Color values must be numeric\n");
		return (0);
	}
	r = ft_atoi(parts[0]);
	g = ft_atoi(parts[1]);
	b = ft_atoi(parts[2]);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		printf_debug("Color values must be between 0 and 255\n");
		return (0);
	}
	return (1);
}

int	parse_color(char *line, t_rgb *color)
{
	char	*trimmed;
	char	**parts;

	if (!line)
		return (0);
	trimmed = ft_strip(line);
	if (!trimmed)
		return (0);
	parts = ft_split(trimmed, ',');
	free(trimmed);
	if (!parts || ft_count_splits(parts) != 3)
	{
		printf_debug("Invalid color format (expected R,G,B)\n");
		ft_free_splits(parts);
		return (0);
	}
	if (!validate_color_values(parts))
	{
		ft_free_splits(parts);
		return (0);
	}
	color->r = ft_atoi(parts[0]);
	color->g = ft_atoi(parts[1]);
	color->b = ft_atoi(parts[2]);
	ft_free_splits(parts);
	return (1);
}

static int	count_map_lines(int fd, int *max_width)
{
	char	*line;
	int		line_count;
	int		len;

	line_count = 0;
	*max_width = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		ft_cancel_newline_at_end(line);
		line_count++;
		len = ft_strlen(line);
		if (len > *max_width)
			*max_width = len;
		free(line);
	}
	return (line_count);
}

static char	**allocate_map(int line_count)
{
	char	**map;

	map = (char **)malloc(sizeof(char *) * (line_count + 1));
	if (!map)
		return (NULL);
	return (map);
}

static void	fill_line_spaces(char *map_line, char *line, int max_width)
{
	int	len;

	ft_strcpy(map_line, line);
	len = ft_strlen(line);
	while (len < max_width)
		map_line[len++] = ' ';
	map_line[max_width] = '\0';
}

char	**read_map_grid(int fd, int *height, int *width)
{
	char	**map;
	char	*line;
	int		max_width;
	int		line_count;
	int		i;

	off_t current_pos = lseek(fd, 0, SEEK_CUR);
	line_count = count_map_lines(fd, &max_width);
	lseek(fd, current_pos, SEEK_SET);
	map = allocate_map(line_count);
	if (!map)
		return (NULL);
	i = 0;
	while ((line = get_next_line(fd)) != NULL && i < line_count)
	{
		ft_cancel_newline_at_end(line);
		map[i] = (char *)malloc(max_width + 1);
		if (!map[i])
		{
			while (--i >= 0)
				free(map[i]);
			free(map);
			free(line);
			return (NULL);
		}
		fill_line_spaces(map[i], line, max_width);
		free(line);
		i++;
	}
	map[line_count] = NULL;
	*height = line_count;
	*width = max_width;
	return (map);
}
