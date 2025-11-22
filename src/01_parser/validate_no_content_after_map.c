/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_no_content_after_map.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 20:31:41 by blucken           #+#    #+#             */
/*   Updated: 2025/11/22 15:59:24 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_line_content(char *line);

int	validate_no_content_after_map(t_data *data, int index)
{
	int		line_num;

	line_num = index - 1;
	printf_debug("validate_no_content_after_map");
	printf_debug("\nindex %d\n line last map: %s", index,
		data->cub_file[index - 2]);
	print_map_debug(data);
	while (data->cub_file[++line_num])
	{
		if (data->cub_file[line_num][0] == '\n'
				|| data->cub_file[line_num][0] == '\0')
			continue ;
		if (check_line_content(data->cub_file[line_num]))
		{
			printf_debug("FAILDED ON %s", data->cub_file[line_num]);
			ft_dprintf(STDERR_FILENO, ERROR_INVALID_CONTENT, line_num,
				data->cub_file[line_num]);
			return (-1);
		}
	}
	return (0);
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
