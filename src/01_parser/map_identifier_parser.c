/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_identifier_parser.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 22:49:22 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:35:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	cleanup_tokens(char **tokens);
static int	process_wall_texture(t_data *data, char **tokens);
static int	process_floor_ceiling(t_data *data, char **tokens, char *line);
static int	process_door_sprite(t_data *data, char **tokens);

int	parse_identifier(t_data *data, char *line)
{
	char	**tokens;
	int		result;

	tokens = ft_split(line, ' ');
	if (!tokens || !tokens[0])
		return (safe_free((void **)&tokens), 0);
	printf_debug("token received : %s\n", tokens[0]);
	result = process_wall_texture(data, tokens);
	if (result != 1)
		return (cleanup_tokens(tokens), result);
	result = process_floor_ceiling(data, tokens, line);
	if (result != 1)
		return (cleanup_tokens(tokens), result);
	result = process_door_sprite(data, tokens);
	cleanup_tokens(tokens);
	if (result == 0)
		return (0);
	else if (result < 0)
		return (-1);
	return (1);
}

static void	cleanup_tokens(char **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
		safe_free((void **)&tokens[i++]);
	safe_free((void **)&tokens);
}

static int	process_wall_texture(t_data *data, char **tokens)
{
	return (handle_wall_texture(data, tokens));
}

static int	process_floor_ceiling(t_data *data, char **tokens, char *line)
{
	return (handle_floor_ceiling(data, tokens, line));
}

static int	process_door_sprite(t_data *data, char **tokens)
{
	return (handle_door_sprite(data, tokens));
}
