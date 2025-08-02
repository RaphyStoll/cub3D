/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_audio_test.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 00:00:00 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/08/02 13:33:58 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

#include "../libs/audio/openal-soft/include/AL/al.h"
#include "../libs/audio/openal-soft/include/AL/alc.h"
#include "../libs/audio/audio_types.h"

void	print_openal_devices(void)
{
	const char	*devices;
	const char	*default_device;

	printf("\n=== OpenAL Device Diagnostics ===\n");
	
	// Lister tous les devices disponibles
	if (alcIsExtensionPresent(NULL, "ALC_ENUMERATE_ALL_EXT"))
	{
		devices = alcGetString(NULL, ALC_ALL_DEVICES_SPECIFIER);
		printf("Available devices:\n");
		while (devices && *devices)
		{
			printf("  - %s\n", devices);
			devices += strlen(devices) + 1;
		}
	}
	else
	{
		printf("Device enumeration not supported\n");
	}

	// Device par défaut
	default_device = alcGetString(NULL, ALC_DEFAULT_DEVICE_SPECIFIER);
	printf("Default device: %s\n", default_device ? default_device : "None");
}

int	test_simple_beep(ALCdevice *device, ALCcontext *context)
{
	ALuint		buffer;
	ALuint		source;
	ALshort		*samples;
	int			sample_rate = 44100;
	int			duration = 2; // 2 secondes
	int			num_samples = sample_rate * duration;
	int			frequency = 440; // Note A4
	int			i;
	ALint		state;

	printf("\n=== Testing Simple Beep Generation ===\n");

	if (!device || !context)
	{
		printf("No audio context for beep test\n");
		return (-1);
	}

	// Générer un beep simple
	samples = malloc(num_samples * sizeof(ALshort));
	if (!samples)
	{
		printf("Failed to allocate memory for beep\n");
		return (-1);
	}

	i = 0;
	while (i < num_samples)
	{
		samples[i] = (ALshort)(32767.0 * 0.3 * 
			sin(2.0 * M_PI * frequency * i / sample_rate));
		i++;
	}

	// Créer buffer et source
	alGenBuffers(1, &buffer);
	alGenSources(1, &source);

	if (alGetError() != AL_NO_ERROR)
	{
		printf("Failed to generate OpenAL objects for beep\n");
		free(samples);
		return (-1);
	}

	// Charger les données audio
	alBufferData(buffer, AL_FORMAT_MONO16, samples, 
		num_samples * sizeof(ALshort), sample_rate);
	alSourcei(source, AL_BUFFER, buffer);
	alSourcef(source, AL_GAIN, 1.0f);

	if (alGetError() != AL_NO_ERROR)
	{
		printf("Failed to setup beep audio data\n");
		alDeleteSources(1, &source);
		alDeleteBuffers(1, &buffer);
		free(samples);
		return (-1);
	}

	printf("Playing test beep (440Hz, 2 secondes)...\n");
	printf("Si vous entendez le beep, l'audio fonctionne!\n");
	alSourcePlay(source);

	// Vérifier le statut pendant la lecture
	do {
		alGetSourcei(source, AL_SOURCE_STATE, &state);
		printf("Source state: %s\n", 
			state == AL_PLAYING ? "PLAYING" :
			state == AL_PAUSED ? "PAUSED" :
			state == AL_STOPPED ? "STOPPED" : "INITIAL");
		sleep(1);
	} while (state == AL_PLAYING);

	printf("Beep finished\n");

	// Nettoyage
	alDeleteSources(1, &source);
	alDeleteBuffers(1, &buffer);
	free(samples);

	return (0);
}

int	main(void)
{
	ALCdevice	*device;
	ALCcontext	*context;
	ALCint		major, minor;
	const char	*version;
	const char	*vendor;
	const char	*renderer;

	printf("╔══════════════════════════════════════╗\n");
	printf("║     SIMPLE AUDIO DIAGNOSTICS         ║\n");
	printf("╚══════════════════════════════════════╝\n");

	// Lister les devices disponibles
	print_openal_devices();

	// Initialiser OpenAL
	printf("\n=== Initializing OpenAL ===\n");
	device = alcOpenDevice(NULL);
	if (!device)
	{
		printf("ERROR: Failed to open audio device\n");
		return (1);
	}
	printf("Audio device opened successfully\n");

	context = alcCreateContext(device, NULL);
	if (!context)
	{
		printf("ERROR: Failed to create audio context\n");
		alcCloseDevice(device);
		return (1);
	}
	printf("Audio context created successfully\n");

	if (!alcMakeContextCurrent(context))
	{
		printf("ERROR: Failed to make context current\n");
		alcDestroyContext(context);
		alcCloseDevice(device);
		return (1);
	}
	printf("Audio context activated successfully\n");

	// Informations du contexte
	printf("\n=== OpenAL Context Info ===\n");
	alcGetIntegerv(device, ALC_MAJOR_VERSION, 1, &major);
	alcGetIntegerv(device, ALC_MINOR_VERSION, 1, &minor);
	printf("OpenAL version: %d.%d\n", major, minor);

	version = alGetString(AL_VERSION);
	vendor = alGetString(AL_VENDOR);
	renderer = alGetString(AL_RENDERER);

	printf("Version: %s\n", version ? version : "Unknown");
	printf("Vendor: %s\n", vendor ? vendor : "Unknown");
	printf("Renderer: %s\n", renderer ? renderer : "Unknown");

	// Test du beep
	test_simple_beep(device, context);

	// Nettoyage
	printf("\n=== Cleanup ===\n");
	alcMakeContextCurrent(NULL);
	alcDestroyContext(context);
	alcCloseDevice(device);
	printf("Audio system cleaned up\n");

	printf("\n╔══════════════════════════════════════╗\n");
	printf("║      DIAGNOSTICS COMPLETED           ║\n");
	printf("╚══════════════════════════════════════╝\n");

	return (0);
}
