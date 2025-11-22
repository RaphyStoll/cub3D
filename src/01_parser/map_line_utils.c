/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_line_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 20:55:13 by blucken           #+#    #+#             */
/*   Updated: 2025/11/22 15:59:39 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_valid_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != ' '
			&& !ft_strchr("NSEW", line[i]) && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

char	*get_first_map_line(t_data *data)
{
	int	index;

	index = -1;
	while (data->cub_file[++index])
	{
		if (data->cub_file[index][0] == '\n'
				|| data->cub_file[index][0] == '\0')
		{
			continue ;
		}
		if (is_valid_map_line(data->cub_file[index]))
			return (data->cub_file[index]);
	}
	return (NULL);
}

void	initialize_map_data(t_data *data)
{
	data->map.width = 0;
	data->map.height = 0;
	data->map.grid = NULL;
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->map.has_floor_texture = 0;
	data->map.has_ceiling_texture = 0;
}
