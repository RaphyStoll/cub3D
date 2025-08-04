/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_wrapper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 14:35:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/04 14:35:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define DR_WAV_IMPLEMENTATION
#include "dr_wav.h"
#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>

/**
 * @brief Load WAV file using dr_wav library
 * @param filepath Path to the WAV file
 * @param audio_data Pointer to store the loaded audio data
 * @param format Pointer to store the OpenAL format
 * @param frequency Pointer to store the sample rate
 * @param size Pointer to store the data size
 * @return true if successful, false otherwise
 * 
 * This function replaces our custom WAV parsing with the robust dr_wav library.
 * It handles all WAV formats and edge cases automatically.
 */
bool	drwav_load_wav_file(const char *filepath, void **audio_data, 
						ALenum *format, ALsizei *frequency, ALsizei *size)
{
	drwav			wav;
	drwav_int16		*sample_data;
	drwav_uint64	total_samples;

	if (!filepath || !audio_data || !format || !frequency || !size)
		return (false);

	// Initialiser dr_wav avec le fichier
	if (!drwav_init_file(&wav, filepath, NULL))
	{
		ft_dprintf(2, "ERROR: Failed to open WAV file: %s\n", filepath);
		return (false);
	}

	// Afficher les informations du fichier WAV
	ft_dprintf(1, "WAV File Info: %u channels, %u Hz, %u bits\n",
		wav.channels, wav.sampleRate, wav.bitsPerSample);

	// Calculer le nombre total d'échantillons
	total_samples = wav.totalPCMFrameCount * wav.channels;

	// Allouer la mémoire pour les données audio (16-bit signed)
	sample_data = malloc(total_samples * sizeof(drwav_int16));
	if (!sample_data)
	{
		ft_dprintf(2, "ERROR: Failed to allocate memory for audio data\n");
		drwav_uninit(&wav);
		return (false);
	}

	// Lire toutes les données audio en 16-bit signed PCM
	drwav_uint64 frames_read = drwav_read_pcm_frames_s16(&wav, wav.totalPCMFrameCount, sample_data);
	if (frames_read != wav.totalPCMFrameCount)
	{
		ft_dprintf(2, "WARNING: Read %llu frames, expected %llu\n", 
			frames_read, wav.totalPCMFrameCount);
	}

	// Debug : afficher les premiers échantillons
	ft_dprintf(1, "First 16 samples: ");
	for (int i = 0; i < 16 && i < total_samples; i++)
	{
		ft_dprintf(1, "%d ", sample_data[i]);
	}
	ft_dprintf(1, "\n");

	// Déterminer le format OpenAL basé sur les canaux
	if (wav.channels == 1)
		*format = AL_FORMAT_MONO16;
	else if (wav.channels == 2)
		*format = AL_FORMAT_STEREO16;
	else
	{
		ft_dprintf(2, "ERROR: Unsupported channel count: %u\n", wav.channels);
		free(sample_data);
		drwav_uninit(&wav);
		return (false);
	}

	// Définir les paramètres de sortie
	*audio_data = sample_data;
	*frequency = wav.sampleRate;
	*size = total_samples * sizeof(drwav_int16);

	ft_dprintf(1, "Successfully loaded WAV: format=%d, freq=%d, size=%d bytes\n",
		*format, *frequency, *size);

	drwav_uninit(&wav);
	return (true);
}
