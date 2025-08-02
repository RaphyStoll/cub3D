/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_diagnostics.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 00:00:00 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/08/02 13:55:37 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	game_print_openal_devices(void)
{
	const char	*devices;
	const char	*default_device;

	printf("\n=== OpenAL Device Diagnostics ===\n");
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
	default_device = alcGetString(NULL, ALC_DEFAULT_DEVICE_SPECIFIER);
	printf("Default device: %s\n", default_device ? default_device : "None");
}

void	game_print_openal_context_info(t_audio_system *audio)
{
	ALCint		major, minor;
	const char	*extensions;
	const char	*version;
	const char	*vendor;
	const char	*renderer;

	printf("\n=== OpenAL Context Info ===\n");
	
	if (!audio || !audio->device || !audio->context)
	{
		printf("No valid audio context\n");
		return ;
	}
	alcGetIntegerv(audio->device, ALC_MAJOR_VERSION, 1, &major);
	alcGetIntegerv(audio->device, ALC_MINOR_VERSION, 1, &minor);
	printf("OpenAL version: %d.%d\n", major, minor);
	version = alGetString(AL_VERSION);
	vendor = alGetString(AL_VENDOR);
	renderer = alGetString(AL_RENDERER);
	extensions = alGetString(AL_EXTENSIONS);
	printf("Version: %s\n", version ? version : "Unknown");
	printf("Vendor: %s\n", vendor ? vendor : "Unknown");
	printf("Renderer: %s\n", renderer ? renderer : "Unknown");
	printf("Extensions: %s\n", extensions ? extensions : "None");
}

void	game_test_audio_output(t_audio_system *audio)
{
	ALfloat	listener_pos[3] = {0.0f, 0.0f, 0.0f};
	ALfloat	listener_vel[3] = {0.0f, 0.0f, 0.0f};
	ALfloat	listener_ori[6] = {0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f};
	ALfloat	gain;
	printf("\n=== Audio Output Test ===\n");
	if (!audio || !audio->context)
	{
		printf("No audio context available\n");
		return ;
	}
	alGetListenerfv(AL_POSITION, listener_pos);
	alGetListenerfv(AL_VELOCITY, listener_vel);
	alGetListenerfv(AL_ORIENTATION, listener_ori);
	alGetListenerf(AL_GAIN, &gain);
	printf("Listener position: (%.2f, %.2f, %.2f)\n", 
		listener_pos[0], listener_pos[1], listener_pos[2]);
	printf("Listener gain: %.2f\n", gain);
	if (audio->sources && audio->source_count > 0)
	{
		ALfloat	source_pos[3];
		ALfloat	source_gain;
		ALint	source_state;

		alGetSourcefv(audio->sources[0].source_id, AL_POSITION, source_pos);
		alGetSourcef(audio->sources[0].source_id, AL_GAIN, &source_gain);
		alGetSourcei(audio->sources[0].source_id, AL_SOURCE_STATE, &source_state);

		printf("Source 0 position: (%.2f, %.2f, %.2f)\n", 
			source_pos[0], source_pos[1], source_pos[2]);
		printf("Source 0 gain: %.2f\n", source_gain);
		printf("Source 0 state: %s\n", 
			source_state == AL_PLAYING ? "PLAYING" :
			source_state == AL_PAUSED ? "PAUSED" :
			source_state == AL_STOPPED ? "STOPPED" : "INITIAL");
		printf("Source 0 internal playing: %s\n", 
			audio->sources[0].playing ? "true" : "false");
		printf("Source 0 internal looping: %s\n", 
			audio->sources[0].looping ? "true" : "false");
	}
	else
	{
		printf("No audio sources available\n");
	}
}

void	game_test_simple_beep(t_audio_system *audio)
{
	ALuint		buffer;
	ALuint		source;
	ALshort		*samples;
	int			sample_rate = 44100;
	int			duration = 1; // 1 seconde
	int			num_samples = sample_rate * duration;
	int			frequency = 440; // Note A4
	int			i;

	printf("\n=== Testing Simple Beep Generation ===\n");

	if (!audio || !audio->context)
	{
		printf("No audio context for beep test\n");
		return ;
	}
	samples = malloc(num_samples * sizeof(ALshort));
	if (!samples)
	{
		printf("Failed to allocate memory for beep\n");
		return ;
	}
	i = 0;
	while (i < num_samples)
	{
		samples[i] = (ALshort)(32767.0 * 0.3 * 
			sin(2.0 * M_PI * frequency * i / sample_rate));
		i++;
	}
	alGenBuffers(1, &buffer);
	alGenSources(1, &source);
	if (alGetError() != AL_NO_ERROR)
	{
		printf("Failed to generate OpenAL objects for beep\n");
		free(samples);
		return ;
	}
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
		return ;
	}
	printf("Playing test beep (440Hz, 1 second)...\n");
	alSourcePlay(source);
	sleep(2);
	alDeleteSources(1, &source);
	alDeleteBuffers(1, &buffer);
	free(samples);
	printf("Beep test completed\n");
}

void	game_run_full_audio_diagnostics(t_audio_system *audio)
{
	printf("\n╔══════════════════════════════════════╗\n");
	printf("║        AUDIO DIAGNOSTICS FULL       ║\n");
	printf("╚══════════════════════════════════════╝\n");

	game_print_openal_devices();
	game_print_openal_context_info(audio);
	game_test_audio_output(audio);
	game_test_simple_beep(audio);

	printf("\n╔══════════════════════════════════════╗\n");
	printf("║      DIAGNOSTICS COMPLETED          ║\n");
	printf("╚══════════════════════════════════════╝\n");
}
