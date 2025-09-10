/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_restoration.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:19:57 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 18:46:15 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Restores the map after flood fill validation by replacing 'V' with '0'
 * @param data Game data structure
 */
void	restore_map_after_flood_fill(t_data *data, char **backup)
{
	int	y;

	if (!data || !data->map.grid || !backup)
		return ;
	y = 0;
	while (y < data->map.height)
	{
		if (data->map.grid[y] && backup[y])
			ft_strcpy(data->map.grid[y], backup[y]);
		y++;
	}
}

char	**backup_map_grid(t_data *data)
{
	char	**backup;
	int		y;
	int		i;

	if (!data || !data->map.grid
		|| !set(&backup, (char **)malloc(sizeof(char *) * data->map.height)))
		return (NULL);
	y = -1;
	while (++y < data->map.height)
	{
		if (data->map.grid[y])
		{
			backup[y] = ft_strdup(data->map.grid[y]);
			if (!backup[y])
			{
				i = 0;
				while (i < y)
					free(backup[i++]);
				return (free(backup), NULL);
			}
		}
		else
			backup[y] = NULL;
	}
	return (backup);
}

void	free_map_backup(t_data *data)
{
	int	i;

	if (data->map.backup)
	{
		i = 0;
		while (i < data->map.height)
		{
			if (data->map.backup[i])
				safe_free((void **)&data->map.backup[i]);
			i++;
		}
		safe_free((void **)&data->map.backup);
	}
}
