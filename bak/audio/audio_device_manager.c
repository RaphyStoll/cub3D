/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_device_manager.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:33:17 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/14 20:33:46 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#ifdef __APPLE__
# include <CoreAudio/CoreAudio.h>
# include <AudioToolbox/AudioToolbox.h>
#endif

static const char	*get_system_default_device(void);
static void			print_available_devices(void);
static int			init_with_best_device(t_data *data);

int	game_manage_audio_device(t_data *data, int action)
{
	int	ret;

	ret = 0;
	if (!data)
		return (false);
	if (action == 0)
		ret = init_with_best_device(data);
	else if (action == 1)
	{
		game_print_audio_routing_info(data);
		ret = 1;
	}
	return (ret);
}

static const char	*get_system_default_device(void)
{
	const char	*default_device;

	default_device = alcGetString(NULL, ALC_DEFAULT_DEVICE_SPECIFIER);
	if (!default_device)
		printf("[AUDIO] Device par défaut système: None\n");
	else
		printf("[AUDIO] Device par défaut système: %s\n", default_device);
	return (default_device);
}

static void	print_available_devices(void)
{
	const char	*devices;
	const char	*cur;

	printf("[AUDIO] Devices disponibles:\n");
	if (!alcIsExtensionPresent(NULL, "ALC_ENUMERATE_ALL_EXT"))
	{
		printf("[AUDIO] Énumération des devices non supportée\n");
		return ;
	}
	devices = alcGetString(NULL, ALC_ALL_DEVICES_SPECIFIER);
	cur = devices;
	while (cur && *cur)
	{
		printf("[AUDIO]   - %s\n", cur);
		cur += ft_strlen(cur) + 1;
	}
}

static int	init_with_best_device(t_data *data)
{
	const char	*device_name;
	ALenum		al_err;

	printf("[AUDIO] ==> Init système audio avec le meilleur device\n");
	print_available_devices();
	device_name = get_system_default_device();
	if (!device_name)
	{
		printf("[AUDIO] ❌ Aucun périphérique audio par défaut détecté\n");
		return (false);
	}
	if (!audio_init(&data->audio_system, 32, 16, device_name))
	{
		printf("[AUDIO] ❌ Échec init audio avec '%s'\n", device_name);
		return (false);
	}
	al_err = alGetError();
	if (al_err != AL_NO_ERROR)
		printf("[AUDIO] Avertissement: Erreur configuration: %d\n", al_err);
	data->audio_system.enabled = true;
	data->audio_system.initialized = true;
	data->audio_system.master_volume = 1.0f;
	printf("[AUDIO] ✅ Système audio initialisé avec succès\n");
	return (true);
}
