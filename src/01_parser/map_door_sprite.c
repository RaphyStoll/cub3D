/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_door_sprite.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 20:20:49 by blucken           #+#    #+#             */
/*   Updated: 2025/07/13 17:35:21 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	handle_door_texture(t_data *data, char **tokens);
static int	handle_sprite_texture(t_data *data, char **tokens);
static int	handle_enemy_texture(t_data *data, char **tokens);
static int	validate_sprite_id(char *token);
static int	add_sprite_config(t_data *data, int sprite_id, char *texture_path);

int	handle_door_sprite(t_data *data, char **tokens)
{
	if (ft_strcmp(tokens[0], "D") == 0 && tokens[1])
		return (handle_door_texture(data, tokens));
	else if (ft_strcmp(tokens[0], "X") == 0 && tokens[1])
		return (handle_enemy_texture(data, tokens));
	else if (validate_sprite_id(tokens[0]) && tokens[1])
		return (handle_sprite_texture(data, tokens));
	return (1);
}

static int	handle_door_texture(t_data *data, char **tokens)
{
	char	*newline;

	newline = ft_strchr(tokens[1], '\n');
	if (newline)
		*newline = '\0';
	data->map.door_texture = ft_strdup(tokens[1]);
	printf_debug("Door texture: %s\n", data->map.door_texture);
	return (0);
}

static int	handle_enemy_texture(t_data *data, char **tokens)
{
	char	*newline;

	newline = ft_strchr(tokens[1], '\n');
	if (newline)
		*newline = '\0';
	data->map.enemy_texture = ft_strdup(tokens[1]);
	printf_debug("Enemy texture: %s\n", data->map.enemy_texture);
	return (0);
}

static int	handle_sprite_texture(t_data *data, char **tokens)
{
	int		sprite_id;
	char	*newline;

	sprite_id = tokens[0][0] - '0';
	newline = ft_strchr(tokens[1], '\n');
	if (newline)
		*newline = '\0';
	return (add_sprite_config(data, sprite_id, tokens[1]));
}

static int	validate_sprite_id(char *token)
{
	return (token && token[0] >= '2' && token[0] <= '9'
		&& ft_strlen(token) == 1);
}

static int	add_sprite_config(t_data *data, int sprite_id, char *texture_path)
{
	if (data->sprite_config_count < 8)
	{
		data->sprite_configs[data->sprite_config_count].id = sprite_id;
		data->sprite_configs[data->sprite_config_count].texture_path
			= ft_strdup(texture_path);
		data->sprite_config_count++;
		printf_debug("Sprite %d texture: %s\n", sprite_id, texture_path);
		return (0);
	}
	else
		return (ft_dprintf(STDERR_FILENO, ERROR_TOO_MANY_SPRITE), -1);
}
