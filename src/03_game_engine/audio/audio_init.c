#include "cub3d.h"
#include "../../../libs/audio/audio_types.h"

static int	init_audio_system(t_data *data);
static void	set_audio_defaults(t_data *data);
static int	load_intro_sound(t_data *data);

int	game_audio_init(t_data *data)
{
	if (!data)
		return (0);
	
	printf("[AUDIO] Initialisation du système audio...\n");
	set_audio_defaults(data);
	if (!init_audio_system(data))
		return (false);
	if (!load_intro_sound(data))
		return (false);
	printf("[AUDIO] ✅ Système audio initialisé avec succès\n");
	return (true);
}

static int	init_audio_system(t_data *data)
{
	if (!audio_init(&data->audio_system, 32, 16))
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to initialize audio system\n");
		return (false);
	}
	// Allouer la structure src pour les paramètres de sources
	data->audio_system.src = malloc(sizeof(t_sources));
	if (!data->audio_system.src)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to allocate src structure\n");
		audio_cleanup(&data->audio_system);
		return (false);
	}
	data->audio_initialized = 1;
	printf_debug("Audio system initialized successfully\n");
	return (true);
}

static void	set_audio_defaults(t_data *data)
{
	data->audio_initialized = 0;
	data->intro_sound_id = -1;
	data->audio_volume = 1.0f;
}

static int	load_intro_sound(t_data *data)
{
	int	sound_id;

	sound_id = audio_load_sound(&data->audio_system, "assets/sounds/intro.wav");
	if (sound_id < 0)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to load intro sound\n");
		return (false);
	}
	data->intro_sound_id = sound_id;
	printf_debug("Intro sound loaded with ID: %d\n", sound_id);
	return (true);
}
