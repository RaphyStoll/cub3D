/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_config_parser.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 12:03:36 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 12:49:42 by blucken          ###   ########.fr       */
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

int	validate_texture_extension(char *texture_path)
{
	int	len;

	if (!texture_path)
		return (0);
	
	// Nettoyer les espaces en début et fin
	while (*texture_path && (*texture_path == ' ' || *texture_path == '\t'))
		texture_path++;
	
	len = ft_strlen(texture_path);
	
	// Supprimer les espaces et newlines à la fin
	while (len > 0 && (texture_path[len - 1] == ' ' || 
		texture_path[len - 1] == '\t' || texture_path[len - 1] == '\n'))
	{
		len--;
	}
	
	if (len < 4)
		return (0);
	
	// Vérifier explicitement l'extension .xpm
	if (ft_strncmp(texture_path + len - 4, ".xpm", 4) != 0)
		return (0);
	
	return (1);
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
		if (check_duplicate_texture_definitions(data, "NO"))
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate texture definition: NO\n");
			result = -1;
		}
		else
		{
			char *newline = ft_strchr(tokens[1], '\n');
			if (newline)
				*newline = '\0';
			if (!validate_texture_extension(tokens[1]))
			{
				ft_dprintf(STDERR_FILENO, "Error: Texture must have .xpm extension: %s\n", tokens[1]);
				result = -1;
			}
			else
				data->map.north_texture = ft_strdup(tokens[1]);
		}
	}
	else if (ft_strcmp(tokens[0], "SO") == 0 && tokens[1])
	{
		if (check_duplicate_texture_definitions(data, "SO"))
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate texture definition: SO\n");
			result = -1;
		}
		else
		{
			char *newline = ft_strchr(tokens[1], '\n');
			if (newline)
				*newline = '\0';
			if (!validate_texture_extension(tokens[1]))
			{
				ft_dprintf(STDERR_FILENO, "Error: Texture must have .xpm extension: %s\n", tokens[1]);
				result = -1;
			}
			else
				data->map.south_texture = ft_strdup(tokens[1]);
		}
	}
	else if (ft_strcmp(tokens[0], "WE") == 0 && tokens[1])
	{
		if (check_duplicate_texture_definitions(data, "WE"))
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate texture definition: WE\n");
			result = -1;
		}
		else
		{
			char *newline = ft_strchr(tokens[1], '\n');
			if (newline)
				*newline = '\0';
			if (!validate_texture_extension(tokens[1]))
			{
				ft_dprintf(STDERR_FILENO, "Error: Texture must have .xpm extension: %s\n", tokens[1]);
				result = -1;
			}
			else
				data->map.west_texture = ft_strdup(tokens[1]);
		}
	}
	else if (ft_strcmp(tokens[0], "EA") == 0 && tokens[1])
	{
		if (check_duplicate_texture_definitions(data, "EA"))
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate texture definition: EA\n");
			result = -1;
		}
		else
		{
			char *newline = ft_strchr(tokens[1], '\n');
			if (newline)
				*newline = '\0';
			if (!validate_texture_extension(tokens[1]))
			{
				ft_dprintf(STDERR_FILENO, "Error: Texture must have .xpm extension: %s\n", tokens[1]);
				result = -1;
			}
			else
				data->map.east_texture = ft_strdup(tokens[1]);
		}
	}
	else if (ft_strcmp(tokens[0], "F") == 0)
	{
		if (data->map.floor_color != -1 || data->map.has_floor_texture)
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate floor definition\n");
			result = -1;
		}
		else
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
	}
	else if (ft_strcmp(tokens[0], "C") == 0)
	{
		if (data->map.ceiling_color != -1 || data->map.has_ceiling_texture)
		{
			ft_dprintf(STDERR_FILENO, "Error: Duplicate ceiling definition\n");
			result = -1;
		}
		else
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
	int		valid_identifier;

	valid_identifier = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		if (line[0] == '\n' || line[0] == '\0')
		{
			safe_free((void **)&line);
			continue;
		}
		int is_map_line = 1;
		for (int i = 0; line[i] && line[i] != '\n'; i++)
		{
			if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && 
				line[i] != 'S' && line[i] != 'E' && line[i] != 'W' && 
				line[i] != 'D' && line[i] != '2' && line[i] != '3' && 
				line[i] != '4' && line[i] != '5' && line[i] != '6' && 
				line[i] != '7' && line[i] != '8' && line[i] != '9' && 
				line[i] != ' ')
			{
				is_map_line = 0;
				break;
			}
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
	
	// Validation stricte : vérifier que TOUTES les configurations requises sont présentes
	if (!data->map.north_texture || !data->map.south_texture || 
		!data->map.west_texture || !data->map.east_texture)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MISSING_CONFIG);
		return (1);
	}
	
	// Validation des couleurs : au moins une couleur floor ET ceiling doivent être définies
	int has_floor_definition = (data->map.floor_color != -1 || data->map.has_floor_texture);
	int has_ceiling_definition = (data->map.ceiling_color != -1 || data->map.has_ceiling_texture);
	
	if (!has_floor_definition)
	{
		ft_dprintf(STDERR_FILENO, "Error: Floor color or texture definition missing\n");
		return (1);
	}
	
	if (!has_ceiling_definition)
	{
		ft_dprintf(STDERR_FILENO, "Error: Ceiling color or texture definition missing\n");
		return (1);
	}
	
	// Note: Using the same texture for multiple walls is allowed, so we don't check for duplicate textures
	
	// Validation supplémentaire du contenu après la carte
	if (validate_no_content_after_map_config(fd) != 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Invalid content found after map configuration\n");
		return (1);
	}
	
	lseek(fd, 0, SEEK_SET);
	printf_debug("End of config parsing - all required elements found :D\n");
	return (0);
}

// Nouvelle fonction pour valider qu'il n'y a pas de contenu invalide après la config
int	validate_no_content_after_map_config(int fd)
{
	char	*line;
	int		found_map = 0;
	
	while ((line = get_next_line(fd)) != NULL)
	{
		// Ignorer les lignes vides
		if (line[0] == '\n' || line[0] == '\0')
		{
			free(line);
			continue;
		}
		
		// Vérifier si c'est une ligne de carte valide
		int is_valid_map_line = 1;
		for (int i = 0; line[i] && line[i] != '\n'; i++)
		{
			if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && 
				line[i] != 'S' && line[i] != 'E' && line[i] != 'W' && 
				line[i] != 'D' && line[i] != '2' && line[i] != '3' && 
				line[i] != '4' && line[i] != '5' && line[i] != '6' && 
				line[i] != '7' && line[i] != '8' && line[i] != '9' && 
				line[i] != ' ')
			{
				is_valid_map_line = 0;
				break;
			}
		}
		
		if (is_valid_map_line)
		{
			found_map = 1;
			free(line);
			continue;
		}
		
		// Si on a déjà trouvé la carte et qu'on trouve autre chose, c'est invalide
		if (found_map)
		{
			// Vérifier si c'est une tentative de redéfinition de configuration
			if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0 ||
				ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0 ||
				ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "C ", 2) == 0)
			{
				free(line);
				return (1); // Configuration après la carte
			}
		}
		
		free(line);
	}
	
	return (0);
}

int	check_duplicate_textures(t_data *data)
{
	if ((data->map.north_texture && data->map.south_texture && 
		 ft_strcmp(data->map.north_texture, data->map.south_texture) == 0) ||
		(data->map.north_texture && data->map.west_texture && 
		 ft_strcmp(data->map.north_texture, data->map.west_texture) == 0) ||
		(data->map.north_texture && data->map.east_texture && 
		 ft_strcmp(data->map.north_texture, data->map.east_texture) == 0) ||
		(data->map.south_texture && data->map.west_texture && 
		 ft_strcmp(data->map.south_texture, data->map.west_texture) == 0) ||
		(data->map.south_texture && data->map.east_texture && 
		 ft_strcmp(data->map.south_texture, data->map.east_texture) == 0) ||
		(data->map.west_texture && data->map.east_texture && 
		 ft_strcmp(data->map.west_texture, data->map.east_texture) == 0))
	{
		return (1);
	}
	return (0);
}

// Nouvelle fonction pour détecter les définitions de textures dupliquées (même identifiant défini plusieurs fois)
int	check_duplicate_texture_definitions(t_data *data, char *identifier)
{
	if (ft_strcmp(identifier, "NO") == 0 && data->map.north_texture)
		return (1);
	if (ft_strcmp(identifier, "SO") == 0 && data->map.south_texture)
		return (1);
	if (ft_strcmp(identifier, "WE") == 0 && data->map.west_texture)
		return (1);
	if (ft_strcmp(identifier, "EA") == 0 && data->map.east_texture)
		return (1);
	return (0);
}

// Nouvelle fonction pour valider qu'un fichier n'a que du contenu après la configuration
int	validate_file_content_order(int fd)
{
	char	*line;
	int		found_map_start = 0;
	int		config_after_map = 0;
	
	lseek(fd, 0, SEEK_SET);
	
	while ((line = get_next_line(fd)) != NULL)
	{
		// Ignorer les lignes vides
		if (line[0] == '\n' || line[0] == '\0')
		{
			free(line);
			continue;
		}
		
		// Vérifier si c'est une ligne de configuration
		int is_config_line = 0;
		if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0 ||
			ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0 ||
			ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "C ", 2) == 0 ||
			ft_strncmp(line, "D ", 2) == 0 || 
			(line[0] >= '2' && line[0] <= '9' && line[1] == ' '))
		{
			is_config_line = 1;
		}
		
		// Vérifier si c'est une ligne de carte
		int is_map_line = 1;
		for (int i = 0; line[i] && line[i] != '\n'; i++)
		{
			if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && 
				line[i] != 'S' && line[i] != 'E' && line[i] != 'W' && 
				line[i] != 'D' && line[i] != '2' && line[i] != '3' && 
				line[i] != '4' && line[i] != '5' && line[i] != '6' && 
				line[i] != '7' && line[i] != '8' && line[i] != '9' && 
				line[i] != ' ')
			{
				is_map_line = 0;
				break;
			}
		}
		
		if (is_map_line && !is_config_line)
		{
			found_map_start = 1;
		}
		else if (is_config_line && found_map_start)
		{
			config_after_map = 1;
		}
		
		free(line);
	}
	
	lseek(fd, 0, SEEK_SET);
	return (config_after_map);
}

// Nouvelle fonction pour valider qu'il n'y a pas de caractères interdits dans le fichier
int	validate_file_characters(char *file_path)
{
	int		fd;
	char	*line;
	int		line_num = 0;
	
	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (1);
	
	while ((line = get_next_line(fd)) != NULL)
	{
		line_num++;
		
		// Vérifier s'il y a des caractères de contrôle invalides ou non-ASCII
		for (int i = 0; line[i]; i++)
		{
			// Autoriser uniquement les caractères ASCII imprimables, espace, tab et newline
			if (line[i] < 9 || (line[i] > 13 && line[i] < 32) || line[i] > 126)
			{
				ft_dprintf(STDERR_FILENO, "Error: Invalid character (ASCII %d) found at line %d, position %d\n", 
					(unsigned char)line[i], line_num, i + 1);
				free(line);
				close(fd);
				return (1);
			}
		}
		
		free(line);
	}
	
	close(fd);
	return (0);
}

// Nouvelle fonction pour détecter du contenu après la carte
int	validate_no_trailing_content(int fd)
{
	char	*line;
	int		found_map_end = 0;
	int		non_empty_after_map = 0;
	
	lseek(fd, 0, SEEK_SET);
	
	while ((line = get_next_line(fd)) != NULL)
	{
		// Si on trouve une ligne qui ne ressemble pas à une carte après avoir trouvé la carte
		int is_empty_line = (line[0] == '\n' || line[0] == '\0');
		
		if (!is_empty_line)
		{
			// Vérifier si c'est une ligne de carte valide
			int is_map_line = 1;
			for (int i = 0; line[i] && line[i] != '\n'; i++)
			{
				if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && 
					line[i] != 'S' && line[i] != 'E' && line[i] != 'W' && 
					line[i] != 'D' && line[i] != '2' && line[i] != '3' && 
					line[i] != '4' && line[i] != '5' && line[i] != '6' && 
					line[i] != '7' && line[i] != '8' && line[i] != '9' && 
					line[i] != ' ')
				{
					is_map_line = 0;
					break;
				}
			}
			
			if (is_map_line)
			{
				found_map_end = 0; // On est encore dans la carte
			}
			else if (found_map_end)
			{
				// On a trouvé du contenu non-vide après la carte
				non_empty_after_map = 1;
			}
			else
			{
				// Configuration ou autre contenu avant la carte
				// Vérifier si on vient de sortir de la carte
				found_map_end = 1;
			}
		}
		
		free(line);
	}
	
	lseek(fd, 0, SEEK_SET);
	return (non_empty_after_map);
}
