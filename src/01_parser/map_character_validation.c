/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_character_validation.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 18:49:30 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 18:51:47 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_char_range(char c, int line_num, int pos);
static int	check_line_characters(char *line, int line_num);
static int	process_file_character_validation(t_data *data);

int	validate_file_characters(t_data *data)
{
	// int	fd;

	// fd = open(file_path, O_RDONLY);
	// if (fd < 0)
	// 	return (1);
	if (process_file_character_validation(data))
		return (1);
	return (0); 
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

static int	process_file_character_validation(t_data *data)
{
	int		line_num;

	line_num = 0;
	while (data->cub_file[line_num])
	{
		if (check_line_characters(data->cub_file[line_num], line_num))
			return (1);
		line_num++;
	}
	return (0);
}
