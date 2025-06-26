/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_config_parser.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 10:42:32 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 10:42:37 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_color(char *line)
{
	char	**rgb;
	int		r;
	int		g;
	int		b;
	int		color;

	printf_debug("Start parsing line : %s\n", line);
	char *newline = ft_strchr(line, '\n');
	if (newline)
		*newline = '\0';
	while (*line == ' ' || *line == '\t')
		line++;
	printf_debug("Parsing color line: '%s'\n", line);
	rgb = ft_split(line, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
	{
		ft_dprintf(STDERR_FILENO, ERROR_COLOR_FMT);
		if (rgb)
		{
			int i = 0;
			while (rgb[i])
				free(rgb[i++]);
			free(rgb);
		}
		return (-1);
	}
	char *trimmed_r = rgb[0];
	char *trimmed_g = rgb[1];
	char *trimmed_b = rgb[2];
	while (*trimmed_r && (*trimmed_r == ' ' || *trimmed_r == '\t'))
		trimmed_r++;
	while (*trimmed_g && (*trimmed_g == ' ' || *trimmed_g == '\t'))
		trimmed_g++;
	while (*trimmed_b && (*trimmed_b == ' ' || *trimmed_b == '\t'))
		trimmed_b++;
	r = ft_atoi(trimmed_r);
	g = ft_atoi(trimmed_g);
	b = ft_atoi(trimmed_b);
	printf_debug("Color components parsed: R:%d G:%d B:%d\n", r, g, b);
	for (int i = 0; rgb[i]; i++)
		free(rgb[i]);
	free(rgb);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		ft_dprintf(STDERR_FILENO, ERROR_COLOR_VALUE);
		return (-1);
	}
	color = create_rgb(r, g, b);
	printf_debug("Color parsed: R:%d G:%d B:%d => 0x%X\n", r, g, b, color);
	return (color);
}

int	check_if_texture_path(char *str)
{
	int	len;

	if (!str)
		return (0);
	while (*str && (*str == ' ' || *str == '\t'))
		str++;
	len = ft_strlen(str);
	if (len > 4 && str[0] == '.' && str[1] == '/')
		return (1);
	return (0);
}

int	parse_identifier(t_data *data, char *line)
{
	char	**tokens;
	int		result;

	tokens = ft_split(line, ' ');
	if (!tokens || !tokens[0])
	{
		if (tokens)
			free(tokens);
		return (0);
	}
	printf_debug("token received : %s\n", tokens[0]);
	result = 0;
	if (ft_strcmp(tokens[0], "NO") == 0 && tokens[1])
	{
		char *newline = ft_strchr(tokens[1], '\n');
		if (newline)
			*newline = '\0';
		data->map.north_texture = ft_strdup(tokens[1]);
	}
	else if (ft_strcmp(tokens[0], "SO") == 0 && tokens[1])
	{
		char *newline = ft_strchr(tokens[1], '\n');
		if (newline)
			*newline = '\0';
		data->map.south_texture = ft_strdup(tokens[1]);
	}
	else if (ft_strcmp(tokens[0], "WE") == 0 && tokens[1])
	{
		char *newline = ft_strchr(tokens[1], '\n');
		if (newline)
			*newline = '\0';
		data->map.west_texture = ft_strdup(tokens[1]);
	}
	else if (ft_strcmp(tokens[0], "EA") == 0 && tokens[1])
	{
		char *newline = ft_strchr(tokens[1], '\n');
		if (newline)
			*newline = '\0';
		data->map.east_texture = ft_strdup(tokens[1]);
	}
	else if (ft_strcmp(tokens[0], "F") == 0)
	{
		char *value_part = ft_strchr(line, 'F');
		if (value_part)
		{
			value_part++;
			if (check_if_texture_path(value_part))
			{
				data->map.has_floor_texture = 1;
				while (*value_part && (*value_part == ' ' || *value_part == '\t'))
					value_part++;
				char *newline = ft_strchr(value_part, '\n');
				if (newline)
					*newline = '\0';
				data->map.floor_texture = ft_strdup(value_part);
				printf_debug("Floor texture path: %s\n", data->map.floor_texture);
			}
			else
			{
				data->map.has_floor_texture = 0;
				data->map.floor_color = parse_color(value_part);
				if (data->map.floor_color == -1)
					result = -1;
			}
		}
		else
			result = -1;
	}
	else if (ft_strcmp(tokens[0], "C") == 0)
	{
		char *value_part = ft_strchr(line, 'C');
		if (value_part)
		{
			value_part++;
			if (check_if_texture_path(value_part))
			{
				data->map.has_ceiling_texture = 1;
				while (*value_part && (*value_part == ' ' || *value_part == '\t'))
					value_part++;
				char *newline = ft_strchr(value_part, '\n');
				if (newline)
					*newline = '\0';
				data->map.ceiling_texture = ft_strdup(value_part);
				printf_debug("Ceiling texture path: %s\n", data->map.ceiling_texture);
			}
			else
			{
				data->map.has_ceiling_texture = 0;
				data->map.ceiling_color = parse_color(value_part);
				if (data->map.ceiling_color == -1)
					result = -1;
			}
		}
		else
			result = -1;
	}
	else if (ft_strcmp(tokens[0], "D") == 0 && tokens[1])
	{
		char *newline = ft_strchr(tokens[1], '\n');
		if (newline)
			*newline = '\0';
		data->map.door_texture = ft_strdup(tokens[1]);
		printf_debug("Door texture: %s\n", data->map.door_texture);
	}
	else if (tokens[0][0] >= '2' && tokens[0][0] <= '9' && ft_strlen(tokens[0]) == 1 && tokens[1])
	{
		int sprite_id = tokens[0][0] - '0';
		char *newline = ft_strchr(tokens[1], '\n');
		if (newline)
			*newline = '\0';
		
		if (data->sprite_config_count < 8)
		{
			data->sprite_configs[data->sprite_config_count].id = sprite_id;
			data->sprite_configs[data->sprite_config_count].texture_path = ft_strdup(tokens[1]);
			data->sprite_config_count++;
			printf_debug("Sprite %d texture: %s\n", sprite_id, tokens[1]);
		}
		else
		{
			ft_dprintf(STDERR_FILENO, "Error: Too many sprite configurations (max 8)\n");
			result = -1;
		}
	}
	else
		result = -1;
	for (int i = 0; tokens[i]; i++) 
		free(tokens[i]);
	free(tokens);
	return (result);
}

int	parse_map_config(t_data *data, int fd)
{
	char	*line;
	int		empty_line_count = 0;
	int		valid_identifier = 0;

	(void)empty_line_count;
	while ((line = get_next_line(fd)) != NULL)
	{
		if (line[0] == '\n' || line[0] == '\0')
		{
			empty_line_count++;
			free(line);
			continue ;
		}
		int i = 0;
		int is_map_line = 1;
		while (line[i] && line[i] != '\n')
		{
			if (line[i] != '0' && line[i] != '1' && line[i] != ' ' && 
				!ft_strchr("NSEW", line[i]) && line[i] != '\t')
			{
				is_map_line = 0;
				break ;
			}
			i++;
		}
		if (is_map_line)
		{
			printf_debug("Found start of map at line: %s\n", line);
			free(line);
			break ;
		}
		int result = parse_identifier(data, line);
		if (result == 0)
			valid_identifier = 1;
		else if (result < 0 && valid_identifier) 
		{
			ft_dprintf(STDERR_FILENO, "Error: Invalid identifier in map configuration\n");
			free(line);
			return (1);
		}
		free(line);
	}
	if (!data->map.north_texture || !data->map.south_texture || 
		!data->map.west_texture || !data->map.east_texture || 
		(data->map.floor_color == -1 && !data->map.has_floor_texture) || 
		(data->map.ceiling_color == -1 && !data->map.has_ceiling_texture))
	{
		ft_dprintf(STDERR_FILENO, ERROR_MISSING_CONFIG);
		return (1);
	}
	lseek(fd, 0, SEEK_SET);
	printf_debug("End of config parsing - all required elements found :D\n");
	return (0);
}
