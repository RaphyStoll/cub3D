/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:53:02 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 15:04:23 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_file_extension(char *file_path)
{
	if (ft_strncmp(file_path + ft_strlen(file_path) - 4, ".cub", 4) != 0)
	{
		ft_printf("Error: Invalid map file extension (must be .cub)\n");
		return (1);
	}
	return (0);
}

static int	validate_file_content(char *file_path)
{
	if (validate_file_characters(file_path) != 0)
		return (1);
	if (validate_file_content_order(file_path) != 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Configuration found after map data\n");
		return (1);
	}
	return (0);
}

static int	parse_map_configuration(t_data *data, char *file_path)
{
	int	fd;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
	{
		ft_printf("Error: Could not open map file\n");
		return (1);
	}
	if (data->debug_mode)
		debug_print_file(file_path);
	printf_debug("Start config parsing\n");
	if (parse_map_config(data, fd) != 0)
	{
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

static int	parse_map_grid_data(t_data *data, char *file_path)
{
	int	fd;

	printf_debug("Start map grid parsing\n");
	fd = open(file_path, O_RDONLY);
	if (fd < 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_OPEN);
		return (1);
	}
	if (parse_map_grid(data, fd, file_path) != 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_INV);
		return (1);
	}
	return (0);
}

static int	validate_map_structure(t_data *data)
{
	if (validate_map_walls(data) != 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Map is not properly enclosed by walls\n");
		return (1);
	}
	if (validate_player_position(data) != 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Player is positioned on the edge of the map\n");
		return (1);
	}
	return (0);
}

static int	initialize_game_objects(t_data *data)
{
	init_doors(data);
	detect_doors(data);
	if (!data->sprites)
	{
		data->max_sprites = data->max_sprites > 0 ? data->max_sprites : 100;
		data->sprites = (t_sprite *)safe_malloc_array(data->max_sprites, sizeof(t_sprite), data);
		if (!data->sprites)
		{
			ft_dprintf(STDERR_FILENO, ERROR_MALLOC);
			return (1);
		}
		ft_memset(data->sprites, 0, sizeof(t_sprite) * data->max_sprites);
		data->sprite_count = 0;
	}
	return (0);
}

static int	finalize_parsing(t_data *data)
{
	if (!data->map.grid)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_INIT);
		return (1);
	}
	if (data->debug_mode)
		printf_debug("=== Processing map for sprites ===\n");
	if (process_map_for_sprites(data) != 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_SPRITE_PROCESS);
		return (1);
	}
	if (load_all_textures(data) != 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_TEXTURES_LOAD);
		return (1);
	}
	if (data->debug_mode && data->map.grid != NULL)
		print_map_debug(data);
	return (0);
}

int	parse_map(t_data *data, char *file_path)
{
	if (validate_file_extension(file_path) != 0)
		return (1);
	if (validate_file_content(file_path) != 0)
		return (1);
	if (parse_map_configuration(data, file_path) != 0)
		return (1);
	if (parse_map_grid_data(data, file_path) != 0)
		return (1);
	if (validate_map_structure(data) != 0)
		return (1);
	if (initialize_game_objects(data) != 0)
		return (1);
	if (finalize_parsing(data) != 0)
		return (1);
	return (0);
}
