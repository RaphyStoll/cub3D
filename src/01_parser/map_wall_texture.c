/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_wall_texture.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:17:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	process_texture_token(t_data *data, char **tokens, char *type);
static int	set_north_south_texture(t_data *data, char **tokens);
static int	set_west_east_texture(t_data *data, char **tokens);
static int	validate_and_clean_token(char **tokens);

int	handle_wall_texture(t_data *data, char **tokens)
{
	if (validate_and_clean_token(tokens) == -1)
		return (-1);
	if (set_north_south_texture(data, tokens) == 0)
		return (0);
	if (set_west_east_texture(data, tokens) == 0)
		return (0);
	return (1);
}

static int	process_texture_token(t_data *data, char **tokens, char *type)
{
	char	*newline;

	if (check_duplicate_texture_definitions(data, type))
	{
		ft_dprintf(STDERR_FILENO, "Error: Duplicate texture definition: %s\n", type);
		return (-1);
	}
	newline = ft_strchr(tokens[1], '\n');
	if (newline)
		*newline = '\0';
	if (!validate_texture_extension(tokens[1]))
	{
		ft_dprintf(STDERR_FILENO, "Error: Texture must have .xpm extension: %s\n", tokens[1]);
		return (-1);
	}
	return (0);
}

static int	set_north_south_texture(t_data *data, char **tokens)
{
	if (ft_strcmp(tokens[0], "NO") == 0 && tokens[1])
	{
		if (process_texture_token(data, tokens, "NO") == -1)
			return (-1);
		data->map.north_texture = ft_strdup(tokens[1]);
		return (0);
	}
	else if (ft_strcmp(tokens[0], "SO") == 0 && tokens[1])
	{
		if (process_texture_token(data, tokens, "SO") == -1)
			return (-1);
		data->map.south_texture = ft_strdup(tokens[1]);
		return (0);
	}
	return (1);
}

static int	set_west_east_texture(t_data *data, char **tokens)
{
	if (ft_strcmp(tokens[0], "WE") == 0 && tokens[1])
	{
		if (process_texture_token(data, tokens, "WE") == -1)
			return (-1);
		data->map.west_texture = ft_strdup(tokens[1]);
		return (0);
	}
	else if (ft_strcmp(tokens[0], "EA") == 0 && tokens[1])
	{
		if (process_texture_token(data, tokens, "EA") == -1)
			return (-1);
		data->map.east_texture = ft_strdup(tokens[1]);
		return (0);
	}
	return (1);
}

static int	validate_and_clean_token(char **tokens)
{
	if (!tokens || !tokens[0] || !tokens[1])
		return (-1);
	return (0);
}
