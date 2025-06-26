/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_line_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 00:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:49:16 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_valid_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != ' ' && 
			!ft_strchr("NSEW", line[i]) && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

char	*get_first_map_line(int fd)
{
	char	*line;

	while ((line = get_next_line(fd)) != NULL)
	{
		if (line[0] == '\n' || line[0] == '\0')
		{
			safe_free((void **)&line);
			continue ;
		}
		if (is_valid_map_line(line))
			return (line);
		safe_free((void **)&line);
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
