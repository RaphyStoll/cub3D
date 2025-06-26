/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_floor_ceiling.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:18:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	process_floor_ceiling_color(t_data *data, char *line, char identifier);
static int	handle_texture_path(t_data *data, char *value_part, char identifier);
static int	handle_color_value(t_data *data, char *value_part, char identifier);
static int	validate_no_duplicate(t_data *data, char identifier);

int	handle_floor_ceiling(t_data *data, char **tokens, char *line)
{
	if (ft_strcmp(tokens[0], "F") == 0)
	{
		if (validate_no_duplicate(data, 'F') == -1)
			return (-1);
		return (process_floor_ceiling_color(data, line, 'F'));
	}
	else if (ft_strcmp(tokens[0], "C") == 0)
	{
		if (validate_no_duplicate(data, 'C') == -1)
			return (-1);
		return (process_floor_ceiling_color(data, line, 'C'));
	}
	return (1);
}

static int	process_floor_ceiling_color(t_data *data, char *line, char identifier)
{
	char	*value_part;

	value_part = ft_strchr(line, identifier);
	if (!value_part)
		return (-1);
	value_part++;
	if (check_if_texture_path(value_part))
		return (handle_texture_path(data, value_part, identifier));
	else
		return (handle_color_value(data, value_part, identifier));
}

static int	handle_texture_path(t_data *data, char *value_part, char identifier)
{
	char	*newline;

	while (*value_part && (*value_part == ' ' || *value_part == '\t'))
		value_part++;
	newline = ft_strchr(value_part, '\n');
	if (newline)
		*newline = '\0';
	if (identifier == 'F')
	{
		data->map.has_floor_texture = 1;
		data->map.floor_texture = ft_strdup(value_part);
	}
	else
	{
		data->map.has_ceiling_texture = 1;
		data->map.ceiling_texture = ft_strdup(value_part);
	}
	return (0);
}

static int	handle_color_value(t_data *data, char *value_part, char identifier)
{
	if (identifier == 'F')
	{
		data->map.has_floor_texture = 0;
		data->map.floor_color = parse_color(value_part);
		return (data->map.floor_color == -1 ? -1 : 0);
	}
	else
	{
		data->map.has_ceiling_texture = 0;
		data->map.ceiling_color = parse_color(value_part);
		return (data->map.ceiling_color == -1 ? -1 : 0);
	}
}

static int	validate_no_duplicate(t_data *data, char identifier)
{
	if (identifier == 'F')
	{
		if (data->map.floor_color != -1 || data->map.has_floor_texture)
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate floor definition\n");
			return (-1);
		}
	}
	else if (identifier == 'C')
	{
		if (data->map.ceiling_color != -1 || data->map.has_ceiling_texture)
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate ceiling definition\n");
			return (-1);
		}
	}
	return (0);
}
