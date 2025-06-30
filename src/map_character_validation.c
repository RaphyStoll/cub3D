/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_character_validation.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:28:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_char_range(char c, int line_num, int pos);
static int	check_line_characters(char *line, int line_num);
static int	process_file_character_validation(int fd);

int	validate_file_characters(char *file_path)
{
	int		fd;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (1);
	if (process_file_character_validation(fd))
	{
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

static int	validate_char_range(char c, int line_num, int pos)
{
	if (c < 9 || (c > 13 && c < 32) || c > 126)
	{
		ft_dprintf(STDERR_FILENO, "Error: Invalid character (ASCII %d) found at line %d, position %d\n", 
			(unsigned char)c, line_num, pos + 1);
		return (1);
	}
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
	while ((line = get_next_line(fd)) != NULL)
	{
		line_num++;
		if (check_line_characters(line, line_num))
		{
			free(line);
			return (1);
		}
		free(line);
	}
	return (0);
}
