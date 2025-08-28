/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_restoration.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 15:18:44 by blucken           #+#    #+#             */
/*   Updated: 2025/08/24 15:18:44 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Restores the map after flood fill validation by replacing 'V' with '0'
 * @param data Game data structure
 */
void restore_map_after_flood_fill(t_data *data, char **backup)
{
	int y;
	if (!data || !data->map.grid || !backup)
		return;
	y = 0;
	while (y < data->map.height)
	{
		if (data->map.grid[y] && backup[y])
			ft_strcpy(data->map.grid[y], backup[y]);
		y++;
	}
}

char **backup_map_grid(t_data *data)
{
	char **backup;
	int y;
	if (!data || !data->map.grid)
		return NULL;
	backup = (char **)malloc(sizeof(char *) * data->map.height);
	if (!backup)
		return NULL;
	y = 0;
	while (y < data->map.height)
	{
		if (data->map.grid[y])
		{
			backup[y] = ft_strdup(data->map.grid[y]);
			if (!backup[y])
			{
				int i = 0;
				while (i < y)
					free(backup[i++]);
				free(backup);
				return NULL;
			}
		}
		else
			backup[y] = NULL;
		y++;
	}
	return backup;
}

void free_map_backup(char **backup, int height)
{
	return ;
	int y = 0;
	if (!backup)
		return;
	while (y < height)
	{
		if (backup[y])
			free(backup[y]);
		y++;
	}
	free(backup);
}
