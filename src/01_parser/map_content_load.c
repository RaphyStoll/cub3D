/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_content_load.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:16:14 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 17:16:40 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	p_m_char(t_data *data, char *line, int i, int *player_found);
static void	process_sprite_char(t_data *data, char c, int i, int j);
static int	process_player_char(t_data *data, t_player_char pc,
				int *player_found);

int	load_map_content(t_data *data, char *file_path, int *p)
{
	t_map_load	ml;

	ft_memset(&ml, 0, sizeof(t_map_load));
	ml.fd = open(file_path, O_RDONLY);
	if (ml.fd < 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_OPEN), -1);
	while ((set(&ml.line, get_next_line(ml.fd))) && ml.i < data->map.height)
	{
		if (skip_line_config(ml.line, &ml.map_started))
		{
			safe_free((void **)&ml.line);
			continue ;
		}
		if (ml.map_started)
		{
			debug_map_loading(ml.line, ml.i + 1, "loading");
			data->map.grid[ml.i] = safe_malloc(data->map.width + 1, data);
			if (!data->map.grid[ml.i] || p_m_char(data, ml.line, ml.i, p) == -1)
				return (safe_free((void **)&ml.line), close(ml.fd), -1);
			ml.i++;
		}
		safe_free((void **)&ml.line);
	}
	data->map.grid[ml.i] = NULL;
	return (safe_free((void **)&ml.line), validate_no_content_after_map(ml.fd));
}

static int	process_player_char(t_data *data, t_player_char pc,
		int *player_found)
{
	if (*player_found)
		return (ft_dprintf(STDERR_FILENO, ERROR_MULTIPLE_PLAYER), -1);
	return (initialize_player(data, pc.i, pc.j, pc.c), *player_found = 1, 0);
}

static int	p_m_char(t_data *data, char *line, int i, int *player_found)
{
	int	j;

	j = 0;
	while (line[j] && line[j] != '\n')
	{
		if (line[j] == 'N' || line[j] == 'S'
			|| line[j] == 'E' || line[j] == 'W')
		{
			if (process_player_char(data, (t_player_char){line[j], i, j, 0},
				player_found))
				return (-1);
		}
		else if (line[j] >= '2' && line[j] <= '9')
			process_sprite_char(data, line[j], i, j);
		else
			data->map.grid[i][j] = line[j];
		j++;
	}
	while (j < data->map.width)
		data->map.grid[i][j++] = ' ';
	data->map.grid[i][j] = '\0';
	return (0);
}

static void	process_sprite_char(t_data *data, char c, int i, int j)
{
	if (!data->sprites)
	{
		data->sprites = (t_sprite *)safe_malloc(sizeof(t_sprite)
				* data->max_sprites, data);
		if (!data->sprites)
			return ;
		ft_memset(data->sprites, 0, sizeof(t_sprite) * data->max_sprites);
	}
	if (data->sprite_count < data->max_sprites)
	{
		data->sprites[data->sprite_count].pos_x = j + 0.5;
		data->sprites[data->sprite_count].pos_y = i + 0.5;
		data->sprites[data->sprite_count].type = c;
		data->sprites[data->sprite_count].is_active = 1;
		data->sprites[data->sprite_count].scale = 1.0;
		data->sprites[data->sprite_count].z_offset = 0;
		data->sprite_count++;
		printf_debug("Added sprite %c at position (%d, %d)\n", c, j, i);
	}
	data->map.grid[i][j] = '0';
}
