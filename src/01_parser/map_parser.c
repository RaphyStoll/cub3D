/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 19:18:04 by blucken           #+#    #+#             */
/*   Updated: 2025/08/28 19:18:07 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_file_extension(char *file_path)
{
	if (ft_strncmp(file_path + ft_strlen(file_path) - 4, ".cub", 4) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_CUB), 1);
	return (0);
}

static int	validate_file_content(char *file_path)
{
	if (validate_file_characters(file_path))
		return (1);
	if (validate_file_content_order(file_path))
		return (ft_dprintf(STDERR_FILENO, ERROR_CONFIG_MAP_DATA), 1);
	return (0);
}

static int	parse_map_configuration(t_data *data, char *file_path)
{
	int	fd;

	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_OPEN), 1);
	if (data->debug_mode)
		debug_print_file(file_path);
	printf_debug("Start config parsing\n");
	if (parse_map_config(data, fd) != 0)
		return (close(fd), 1);
	return (close(fd), 0);
}

static int	parse_map_grid_data(t_data *data, char *file_path)
{
	int	fd;

	printf_debug("Start map grid parsing\n");
	fd = open(file_path, O_RDONLY);
	if (fd < 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_OPEN), 1);
	if (parse_map_grid(data, fd, file_path) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_INV), 1);
	return (0);
}

static int	validate_map_structure(t_data *data)
{
	if (validate_map_walls(data) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_WALLS), 1);
	if (validate_player_position(data) != 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_WALLS), 1);
	return (0);
}

static int	initialize_game_objects(t_data *data)
{
	init_doors(data);
	detect_doors(data);
	if (!data->sprites)
	{
		data->max_sprites = data->max_sprites > 0 ? data->max_sprites : 100;
		data->sprites = (t_sprite *)safe_malloc_array(data->max_sprites,
				sizeof(t_sprite), data);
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

static int	initialize_sprites(t_data *data)
{
	if (!data->map.grid)
		return (ft_dprintf(STDERR_FILENO, ERROR_MAP_INIT), 1);
	if (data->debug_mode)
		printf_debug("=== Processing map for sprites ===\n");
	if (process_map_for_sprites(data))
		return (ft_dprintf(STDERR_FILENO, ERROR_SPRITE_PROCESS), 1);
	return (0);
}
static int	textures_loader(t_data *data)
{
	if (load_all_textures(data))
		return (ft_dprintf(STDERR_FILENO, ERROR_TEXTURES_LOAD), 1);
	if (data->debug_mode && data->map.grid)
		print_map_debug(data);
	return (0);
}

int	parse_map(t_data *data, char *file_path)
{
	if (validate_file_extension(file_path))
		return (1);
	if (validate_file_content(file_path))
		return (1);
	if (parse_map_configuration(data, file_path))
		return (1);
	if (parse_map_grid_data(data, file_path))
		return (1);
	if (validate_map_structure(data))
		return (1);
	if (flood_fill_validation(data, (int)(data->player.pos_x - 0.5),
		(int)(data->player.pos_y - 0.5)))
		return (1);
	data->map.grid = data->map.backup;
	printf_debug("=== END OF FLOODFILL ===");
	print_map_debug(data);
	if (initialize_game_objects(data))
		return (1);
	if (initialize_sprites(data))
		return (1);
	if (textures_loader(data))
		return (1);
	return (0);
}
