/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_character_validation.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 13:45:15 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 17:41:02 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_char_range(char c, int line_num, int pos);
static int	check_line_characters(char *line, int line_num);
static int	process_file_character_validation(int fd);

int	validate_file_characters(char *file_path)
{
	int	fd;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (1);
	if (process_file_character_validation(fd))
		return (close(fd), 1);
	return (close(fd), 0);
}

static int	validate_char_range(char c, int line_num, int pos)
{
	if (c < 9 || (c > 13 && c < 32) || c > 126)
		return (ft_dprintf(STDERR_FILENO, ERROR_INVALID_CHAR,
				(unsigned char)c, line_num, pos + 1), 1);
	return (0);
}

static int	check_line_characters(char *line, int line_num)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (validate_char_range(line[i], line_num, i))
			return (1);
		i++;
	}
	return (0);
}

static int	process_file_character_validation(int fd)
{
	char	*line;
	int		line_num;

	line_num = 0;
	while ((set(&line, get_next_line(fd))))
	{
		line_num++;
		if (check_line_characters(line, line_num))
			return (safe_free((void **)&line), 1);
		safe_free((void **)&line);
	}
	return (0);
}
