/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_background.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:09:23 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/14 20:10:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	create_music_source(t_data *data);
static int	start_music_playback(t_data *data);
static void	configure_source_params(t_data *data, int source_id);
static void	debug_audio_info(t_data *data);

/**
 * Démarre la musique d'intro en boucle
 * @param data Structure principale du jeu
 * @return 1 en cas de succès, 0 en cas d'erreur
 */
int	game_start_intro_music(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (false);
	if (data->intro_sound_id < 0)
		return (false);
	debug_audio_info(data);
	if (!create_music_source(data))
		return (false);
	if (!start_music_playback(data))
		return (false);
	printf_debug("Intro music started in loop mode\n");
	return (true);
}

static void	debug_audio_info(t_data *data)
{
	printf_debug("=== AUDIO DEBUG INFO ===\n");
	printf_debug("Intro sound ID: %d\n", data->intro_sound_id);
	if (data->audio_initialized)
		printf_debug("Audio initialized: YES\n");
	else
		printf_debug("Audio initialized: NO\n");
	printf_debug("Audio volume: %.2f\n", data->audio_volume);
	if (data->intro_sound_id >= 0)
		printf_debug("Buffer %d is being used for intro sound\n",
			data->intro_sound_id);
	printf_debug("=======================\n");
}

static int	create_music_source(t_data *data)
{
	int	source_id;

	source_id = audio_create_source(&data->audio_system, data->intro_sound_id,
			false);
	if (source_id < 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to create audio source\n");
		return (false);
	}
	configure_source_params(data, source_id);
	return (true);
}

static void	configure_source_params(t_data *data, int source_id)
{
	data->audio_system.src->source_index = source_id;
	data->audio_system.src->looping = true;
	data->audio_system.src->volume = data->audio_volume;
	data->audio_system.src->playing = true;
}

static int	start_music_playback(t_data *data)
{
	if (!audio_play_source(&data->audio_system))
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to start intro music\n");
		return (false);
	}
	return (true);
}
