/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_identifier_parser.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 14:08:40 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 14:08:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	cleanup_tokens(char **tokens);

int	parse_identifier(t_data *data, char *line)
{
	char	**tokens;
	int		result;

	tokens = ft_split(line, ' ');
	if (!tokens || !tokens[0])
		return (safe_free((void **)&tokens), 0);
	printf_debug("token received : %s\n", tokens[0]);
	result = handle_wall_texture(data, tokens);
	if (result != 1)
		return (cleanup_tokens(tokens), result);
	result = handle_floor_ceiling(data, tokens, line);
	if (result != 1)
		return (cleanup_tokens(tokens), result);
	result = handle_door_sprite(data, tokens);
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
