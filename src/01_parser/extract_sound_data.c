/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_sound_data.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 01:26:45 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:31:42 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	find_sond_line(t_data *data, char *trimmed);
static bool	extract(int fd, t_data *data);

bool	extract_sound_data(t_data *data, char *file_path)
{
	int		fd;
	bool	found;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (false);
	found = extract(fd, data);
	data->sounds.sound_enable = found;
	close(fd);
	return (found);
}

static bool	extract(int fd, t_data *data)
{
	char	*line;
	bool	found;
	char	*trimmed;

	found = false;
	while (true)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		trimmed = ft_strtrim(line, " \t\n\r");
		free(line);
		line = NULL;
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
