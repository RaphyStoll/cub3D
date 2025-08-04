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
		return (0);
	if (data->intro_sound_id < 0)
		return (0);
	
	// Debug: Afficher les informations audio
	debug_audio_info(data);
	
	if (!create_music_source(data))
		return (0);
	if (!start_music_playback(data))
		return (0);
	printf_debug("Intro music started in loop mode\n");
	return (1);
}

static void	debug_audio_info(t_data *data)
{
	printf_debug("=== AUDIO DEBUG INFO ===\n");
	printf_debug("Intro sound ID: %d\n", data->intro_sound_id);
	printf_debug("Audio initialized: %s\n", data->audio_initialized ? "YES" : "NO");
	printf_debug("Audio volume: %.2f\n", data->audio_volume);
	
	// Si vous avez accès aux propriétés du buffer, ajoutez-les ici
	if (data->intro_sound_id >= 0)
	{
		printf_debug("Buffer %d is being used for intro sound\n", data->intro_sound_id);
		// TODO: Ajouter des logs sur les propriétés du buffer (format, taille, etc.)
	}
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