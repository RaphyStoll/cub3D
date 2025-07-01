/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_config.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:40:49 by blucken           #+#    #+#             */
/*   Updated: 2025/07/01 11:40:50 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	process_config_line(t_data *data, char *line, \
	int *valid_identifier);
static int	handle_empty_line(char *line);
static int	handle_map_line(char *line);
static int	handle_identifier_line(t_data *data, char *line, \
	int *valid_identifier);

int	parse_map_config(t_data *data, int fd)
{
	char	*line;
	int		valid_identifier;
	int		process_result;

	valid_identifier = 0;
	while ((set(&line, get_next_line(fd))))
	{
		process_result = process_config_line(data, line, &valid_identifier);
		if (process_result == 1)
			return (safe_free((void **)&line), 1);
		if (process_result == 2)
		{
			safe_free((void **)&line);
			break ;
		}
		safe_free((void **)&line);
	}
	if (validate_required_config(data) != 0)
		return (1);
	if (validate_no_content_after_map_config(fd) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_CONFIG_MAP_DATA), 1);
	printf_debug("End of config parsing - all required elements found :D\n");
	return (0);
}

static int	process_config_line(t_data *data, char *line, int *valid_identifier)
{
	if (handle_empty_line(line) == 0)
		return (0);
	if (handle_map_line(line) == 2)
		return (2);
	return (handle_identifier_line(data, line, valid_identifier));
}

static int	handle_empty_line(char *line)
{
	if (line[0] == '\n' || line[0] == '\0')
		return (0);
	return (1);
}

static int	handle_map_line(char *line)
{
	if (is_map_line(line))
	{
		printf_debug("Found start of map at line: %s\n", line);
		return (2);
	}
	return (1);
}

static int	handle_identifier_line(t_data *data, char *line, \
	int *valid_identifier)
{
	int	result;

	result = parse_identifier(data, line);
	if (result == 0)
		*valid_identifier = 1;
	else if (result < 0 && *valid_identifier)
		return (ft_dprintf(STDERR_FILENO, ERROR_INVALID_IDENTIFIER), 1);
	return (0);
}
