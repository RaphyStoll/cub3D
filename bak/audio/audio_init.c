/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:10:28 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/14 20:10:29 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "../../../libs/audio/audio_types.h"

static int	init_audio_system(t_data *data);
static void	set_audio_defaults(t_data *data);
static int	load_intro_sound(t_data *data);

int	game_audio_init(t_data *data)
{
	if (!data)
		return (false);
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
	if (!audio_init(&data->audio_system, 32, 16, NULL))
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to initialize audio system\n");
		return (false);
	}
	data->audio_system.src = malloc(sizeof(t_sources));
	if (!data->audio_system.src)
	{
		ft_dprintf(STDERR_FILENO, "Error: Failed to allocate src structure\n");
		audio_cleanup(&data->audio_system);
		return (false);
	}
	ft_memset(data->audio_system.src, 0, sizeof(t_sources));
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
