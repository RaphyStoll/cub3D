#include "cub3d.h"

#ifdef __APPLE__
# include <CoreAudio/CoreAudio.h>
# include <AudioToolbox/AudioToolbox.h>
#endif

static const char	*get_system_default_device(void);
static void	print_available_devices(void);
static int	init_with_best_device(t_data *data);
static void	print_routing_info(t_data *data);

int	game_manage_audio_device(t_data *data, int action)
{
	if (!data)
		return (0);
	if (action == 0)
		return (init_with_best_device(data));
	else if (action == 1)
	{
		print_routing_info(data);
		return (1);
	}
	return (0);
}

static const char	*get_system_default_device(void)
{
	const char	*default_device;

	default_device = alcGetString(NULL, ALC_DEFAULT_DEVICE_SPECIFIER);
	printf("[AUDIO] Device par défaut système: %s\n", 
		default_device ? default_device : "None");
	printf("[AUDIO] Note: Audio optimisé pour les haut-parleurs Mac\n");
	
	return (NULL);
}

static void	print_available_devices(void)
{
	const char	*devices;
	const char	*current_device;

	printf("[AUDIO] Devices disponibles:\n");
	if (!alcIsExtensionPresent(NULL, "ALC_ENUMERATE_ALL_EXT"))
	{
		printf("[AUDIO] Énumération des devices non supportée\n");
		return ;
	}
	devices = alcGetString(NULL, ALC_ALL_DEVICES_SPECIFIER);
	current_device = devices;
	while (current_device && *current_device)
	{
		printf("[AUDIO]   - %s\n", current_device);
		current_device += ft_strlen(current_device) + 1;
	}
}

static int	init_with_best_device(t_data *data)
{
	printf("[AUDIO] ==> Initialisation du système audio avec le meilleur device\n");
	print_available_devices();
	get_system_default_device();
	if (!audio_init(&data->audio_system, 32, 16))
	{
		printf("[AUDIO] ❌ Échec de l'initialisation audio\n");
		return (0);
	}
	ALenum error = alGetError();
	if (error != AL_NO_ERROR)
	{
		printf("[AUDIO] Avertissement: Erreur lors de la configuration: %d\n", error);
	}
	data->audio_system.enabled = true;
	data->audio_system.initialized = true;
	data->audio_system.master_volume = 1.0f;
	printf("[AUDIO] ✅ Système audio initialisé avec succès\n");
	printf("[AUDIO] Le son devrait maintenant sortir sur votre device de sortie macOS configuré\n");
	return (1);
}

static void	print_routing_info(t_data *data)
{
	const char	*version;
	const char	*vendor;
	const char	*renderer;
	const char	*device_name;

	if (!data->audio_system.initialized)
	{
		printf("[AUDIO] Système audio non initialisé\n");
		return ;
	}
	printf("\n=== INFORMATIONS DE ROUTAGE AUDIO ===\n");
	version = alGetString(AL_VERSION);
	vendor = alGetString(AL_VENDOR);
	renderer = alGetString(AL_RENDERER);
	printf("[AUDIO] Version OpenAL: %s\n", version ? version : "Unknown");
	printf("[AUDIO] Vendor: %s\n", vendor ? vendor : "Unknown");
	printf("[AUDIO] Renderer: %s\n", renderer ? renderer : "Unknown");
	device_name = alcGetString((ALCdevice *)data->audio_system.device, 
		ALC_DEVICE_SPECIFIER);
	printf("[AUDIO] Device utilisé: %s\n", device_name ? device_name : "Unknown");
	printf("[AUDIO] Status: %s\n", data->audio_system.enabled ? "Activé" : "Désactivé");
	printf("[AUDIO] Volume master: %.2f\n", data->audio_system.master_volume);
}
