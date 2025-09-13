/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_sound_data.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 20:57:52 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 20:58:52 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	find_sond_line(t_data *data, char *trimmed);
static bool	extract(t_data *data);

bool	extract_sound_data(t_data *data)
{
	bool	found;

	found = extract(data);
	data->sounds.sound_enable = found;
	return (found);
}

static bool	extract(t_data *data)
{
	bool	found;
	int		index;
	char	*trimmed;

	index = -1;
	found = false;
	while (true)
	{
		if (data->cub_file[++index] == NULL)
			break ;
		trimmed = ft_strtrim(data->cub_file[index], " \t\n\r");
		if (!trimmed)
			break ;
		if (find_sond_line(data, trimmed))
		{
			found = true;
			free(trimmed);
			break ;
		}
		free(trimmed);
	}
	return (found);
}

static bool	find_sond_line(t_data *data, char *trimmed)
{
	char	*p;
	char	*path;

	if (!(trimmed[0] == 'A' && (trimmed[1] == ' ' || trimmed[1] == '\t')))
		return (false);
	p = trimmed + 1;
	while (*p == ' ' || *p == '\t')
		p++;
	path = ft_strtrim(p, " \t");
	if (!path || path[0] == '\0')
	{
		if (path)
			free(path);
		ft_dprintf(STDERR_FILENO, ERROR_SOUND_FILE, "<empty path>");
		return (false);
	}
	if (data->sounds.path)
		free(data->sounds.path);
	data->sounds.path = path;
	return (true);
}
