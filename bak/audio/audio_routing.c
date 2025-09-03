/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_routing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:08:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/14 20:09:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void			print_status(t_data *data);
static const char	*safe_al_string(ALenum param);

void	game_print_audio_routing_info(t_data *data)
{
	const char	*version;
	const char	*vendor;
	const char	*renderer;
	const char	*dev_name;

	if (!data || !data->audio_system.initialized)
	{
		printf("[AUDIO] Système audio non initialisé\n");
		return ;
	}
	printf("\n=== INFORMATIONS DE ROUTAGE AUDIO ===\n");
	version = safe_al_string(AL_VERSION);
	vendor = safe_al_string(AL_VENDOR);
	renderer = safe_al_string(AL_RENDERER);
	dev_name = alcGetString((ALCdevice *)data->audio_system.device,
			ALC_DEVICE_SPECIFIER);
	if (!dev_name)
		dev_name = "Unknown";
	printf("[AUDIO] Version OpenAL: %s\n", version);
	printf("[AUDIO] Vendor: %s\n", vendor);
	printf("[AUDIO] Renderer: %s\n", renderer);
	printf("[AUDIO] Device utilisé: %s\n", dev_name);
	print_status(data);
}

static const char	*safe_al_string(ALenum param)
{
	const char	*s;

	s = alGetString(param);
	if (!s)
		return ("Unknown");
	return (s);
}

static void	print_status(t_data *data)
{
	const char	*status;

	if (data->audio_system.enabled)
		status = "Activé";
	else
		status = "Désactivé";
	printf("[AUDIO] Status: %s\n", status);
	printf("[AUDIO] Volume master: %.2f\n", data->audio_system.master_volume);
}
