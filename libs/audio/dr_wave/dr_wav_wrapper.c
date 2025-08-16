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
#include "my_dr_wav.h"
#include <stdlib.h>

static bool	wav_init_from_file(const char *filepath, drwav *wav);
static bool	wav_select_openal_format(const drwav *wav, ALenum *format);
static void	wav_read_all_frames_s16(drwav *wav, drwav_int16 *samples);
static bool	wav_alloc_samples(const drwav *wav, drwav_int16 **out_samples,
				drwav_uint64 *out_total_samples);

bool	drwav_load_wav_file(const char *filepath, t_wav_buffer *buf)
{
	drwav			wav;
	drwav_int16		*samples;
	drwav_uint64	total_samples;

	if (!filepath || !buf)
		return (false);
	if (!wav_init_from_file(filepath, &wav))
		return (false);
	if (!wav_alloc_samples(&wav, &samples, &total_samples))
		return (drwav_uninit(&wav), false);
	wav_read_all_frames_s16(&wav, samples);
	if (!wav_select_openal_format(&wav, &buf->format))
		return (free(samples), drwav_uninit(&wav), false);
	buf->data = samples;
	buf->frequency = (ALsizei)wav.sampleRate;
	buf->size = (ALsizei)(total_samples * sizeof(drwav_int16));
	drwav_uninit(&wav);
	return (true);
}

// Helpers (single-responsibility)
static bool	wav_init_from_file(const char *filepath, drwav *wav)
{
	if (!filepath || !wav)
		return (false);
	if (!drwav_init_file(wav, filepath, NULL))
	{
		ft_dprintf(2, "ERROR: Failed to open WAV file: %s\n", filepath);
		return (false);
	}
	return (true);
}

static bool	wav_alloc_samples(const drwav *wav, drwav_int16 **out_samples,
		drwav_uint64 *out_total_samples)
{
	drwav_uint64	total;

	if (!wav || !out_samples || !out_total_samples)
		return (false);
	total = wav->totalPCMFrameCount * wav->channels;
	*out_samples = (drwav_int16 *)malloc(total * sizeof(drwav_int16));
	if (!*out_samples)
	{
		ft_dprintf(2, "ERROR: Failed to allocate memory for audio data\n");
		return (false);
	}
	*out_total_samples = total;
	return (true);
}

static void	wav_read_all_frames_s16(drwav *wav, drwav_int16 *samples)
{
	drwav_uint64	frames_read;

	if (!wav || !samples)
		return ;
	frames_read = drwav_read_pcm_frames_s16(wav, wav->totalPCMFrameCount,
			samples);
	if (frames_read != wav->totalPCMFrameCount)
		ft_dprintf(2, "WARNING: Read %llu frames, expected %llu\n",
			frames_read, wav->totalPCMFrameCount);
}

static bool	wav_select_openal_format(const drwav *wav, ALenum *format)
{
	if (!wav || !format)
		return (false);
	if (wav->channels == 1)
		*format = AL_FORMAT_MONO16;
	else if (wav->channels == 2)
		*format = AL_FORMAT_STEREO16;
	else
	{
		ft_dprintf(2, "ERROR: Unsupported channel count: %u\n", wav->channels);
		return (false);
	}
	return (true);
}
