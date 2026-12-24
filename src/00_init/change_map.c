/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by raphalme          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Loads a map as if the game had just started on it. */
void	change_map(t_data *data, int index)
{
	game_audio_cleanup(data);
	cleanup_map(data);
	ft_memset(&data->sounds, 0, sizeof(t_sound));
	ft_memset(&data->keys, 0, sizeof(t_keys));
	ft_memset(&data->death, 0, sizeof(t_death));
	data->death.x_osc = -100;
	data->player_is_dead = false;
	data->menu.sounds_loaded = false;
	set_blur_params(data, -0.10, 3.00);
	data->map_index = index;
	data->aa.config.taa.first_frame = true;
	if (parse_map(data, data->map_paths[index]) != 0
		|| parse_sound(data) != 0)
	{
		ft_dprintf(STDERR_FILENO, ERROR_MAP_PARSING);
		cleanup(data);
		exit(1);
	}
	init_goal(data);
}

void	replay_map(t_data *data)
{
	change_map(data, data->map_index);
	data->state = GAME;
	state_machine(data);
}

/* Back to the list when there is a choice of maps, out of the game otherwise. */
void	leave_game(t_data *data)
{
	if (data->map_count > 1)
	{
		sound_stop_menu(data);
		data->menu.sounds_loaded = false;
		data->state = SELECT;
		state_machine(data);
	}
	else
		exit_handler(data);
}

/* "maps/good/server_room.cub" becomes "Server Room". */
void	map_name(const char *path, char *name, int size)
{
	const char	*start;
	int			i;

	start = ft_strrchr(path, '/');
	if (start)
		start++;
	else
		start = path;
	i = 0;
	while (start[i] && start[i] != '.' && i < size - 1)
	{
		name[i] = start[i];
		if (start[i] == '_')
			name[i] = ' ';
		else if (i == 0 || start[i - 1] == '_')
			name[i] = ft_toupper(start[i]);
		i++;
	}
	name[i] = '\0';
}
