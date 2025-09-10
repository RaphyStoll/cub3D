/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 16:10:38 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 20:12:24 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_file_extension(char *file_path);
static int	validate_file_content(char *file_path);
static int	parse_map_configuration(t_data *data, char *file_path);
static int	parse_map_grid_data(t_data *data, char *file_path);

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
	free_2d_array(&data->map.grid);
	data->map.grid = data->map.backup;
	printf_debug("End of floodfill, map reset on backup\n");
	print_map_debug(data);
	if (initialize_game_objects(data))
		return (1);
	if (initialize_sprites(data))
		return (1);
	if (textures_loader(data))
		return (1);
	return (0);
}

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
