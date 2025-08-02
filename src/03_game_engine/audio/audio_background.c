#include "cub3d.h"

static int	create_music_source(t_data *data);
static int	start_music_playback(t_data *data);
static void	configure_source_params(t_data *data, int source_id);

/**
 * Démarre la musique d'intro en boucle
 * @param data Structure principale du jeu
 * @return 1 en cas de succès, 0 en cas d'erreur
 */
int	game_start_intro_music(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (0);
	if (data->intro_sound_id < 0)
		return (0);
	if (!create_music_source(data))
		return (0);
	if (!start_music_playback(data))
		return (0);
	printf_debug("Intro music started in loop mode\n");
	return (1);
}

static int	create_music_source(t_data *data)
{
	int	source_id;

	source_id = audio_create_source(&data->audio_system, data->intro_sound_id,
		false);
	if (source_id < 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to create audio source\n");
		return (0);
	}
	configure_source_params(data, source_id);
	return (1);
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
		return (0);
	}
	return (1);
}