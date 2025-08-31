/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_analyser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:35:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/07 14:35:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"
#include "../audio.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <string.h>

#define HIGH_PER "High sample rate may impact performance"
#define TO_HIGH "File size > 5MB - Consider compression for gaming"
#define COMPATI "Multi-channel audio - Check OpenAL compatibility"

static bool	analyze_wav_properties(drwav *wav, t_wav_analysis *analysis);
static void	calculate_derived_properties(t_wav_analysis *analysis);
static void	evaluate_gaming_optimization(t_wav_analysis *analysis);
static void	generate_format_descriptions(t_wav_analysis *analysis);

/**
 * @brief Analyze a WAV file and return detailed information
 * @param filepath Path to the WAV file to analyze
 * @return Pointer to analysis structure, NULL on error
 */
t_wav_analysis	*drwav_analyze_file(const char *filepath)
{
	drwav			wav;
	t_wav_analysis	*analysis;

	if (!filepath)
		return (NULL);
	analysis = ft_calloc(1, sizeof(t_wav_analysis));
	if (!analysis)
		return (NULL);
	analysis->filename = ft_strdup(filepath);
	if (!drwav_init_file(&wav, filepath, NULL))
	{
		ft_dprintf(2, "ERROR: Cannot open WAV file: %s\n", filepath);
		return (drwav_free_analysis(analysis), NULL);
	}
	if (!analyze_wav_properties(&wav, analysis))
	{
		drwav_uninit(&wav);
		return (drwav_free_analysis(analysis), NULL);
	}
	calculate_derived_properties(analysis);
	evaluate_gaming_optimization(analysis);
	generate_format_descriptions(analysis);
	drwav_uninit(&wav);
	return (analysis);
}

/**
 * @brief Extract basic WAV properties from drwav structure
 * @param wav Pointer to initialized drwav structure
 * @param analysis Pointer to analysis structure to fill
 * @return true if successful, false otherwise
 */
static bool	analyze_wav_properties(drwav *wav, t_wav_analysis *analysis)
{
	if (!wav || !analysis)
		return (false);
	analysis->sample_rate = wav->sampleRate;
	analysis->channels = wav->channels;
	analysis->bits_per_sample = wav->bitsPerSample;
	analysis->format_tag = wav->translatedFormatTag;
	analysis->total_frames = wav->totalPCMFrameCount;
	analysis->data_size_bytes = wav->dataChunkDataSize;
	return (true);
}

/**
 * @brief Calculate derived properties like duration, bitrate, file size
 * @param analysis Pointer to analysis structure
 */
static void	calculate_derived_properties(t_wav_analysis *analysis)
{
	if (analysis->sample_rate > 0)
		analysis->duration_seconds = (double)analysis->total_frames
			/ (double)analysis->sample_rate;
	analysis->file_size_mb = (double)analysis->data_size_bytes
		/ (1024.0 * 1024.0);
	if (analysis->sample_rate > 0 && analysis->channels > 0
		&& analysis->bits_per_sample > 0)
		analysis->bitrate_kbps = (double)(analysis->sample_rate
				* analysis->channels * analysis->bits_per_sample) / 1000.0;
}

/**
 * @brief Evaluate gaming optimization and set flags
 * @param analysis Pointer to analysis structure
 */
static void	evaluate_gaming_optimization(t_wav_analysis *analysis)
{
	analysis->warning_count = 0;
	analysis->is_cd_quality = (analysis->sample_rate == 44100
			&& analysis->bits_per_sample == 16 && analysis->channels == 2);
	analysis->is_high_res = (analysis->sample_rate >= 96000
			|| analysis->bits_per_sample >= 24);
	if (analysis->file_size_mb > 5.0)
		if (analysis->warning_count < 8)
			analysis->warnings[analysis->warning_count++] = ft_strdup(TO_HIGH);
	if (analysis->sample_rate > 48000)
		if (analysis->warning_count < 8)
			analysis->warnings[analysis->warning_count++] = ft_strdup(HIGH_PER);
	if (analysis->channels > 2)
		if (analysis->warning_count < 8)
			analysis->warnings[analysis->warning_count++] = ft_strdup(COMPATI);
	if (analysis->format_tag != DR_WAVE_FORMAT_PCM
		&& analysis->format_tag != DR_WAVE_FORMAT_IEEE_FLOAT)
	{
		if (analysis->warning_count < 8)
			analysis->warnings[analysis->warning_count++]
				= ft_strdup("Compressed format - May require special handling");
		analysis->needs_conversion = true;
	}
	analysis->is_game_optimized = (analysis->file_size_mb <= 2.0
			&& analysis->sample_rate <= 48000 && analysis->channels <= 2
			&& analysis->format_tag == DR_WAVE_FORMAT_PCM);
}

/**
 * @brief Generate human-readable format descriptions
 * @param analysis Pointer to analysis structure
 */
static void	generate_format_descriptions(t_wav_analysis *analysis)
{
	if (analysis->format_tag == DR_WAVE_FORMAT_PCM)
		analysis->format_name = ft_strdup("PCM (Uncompressed)");
	else if (analysis->format_tag == DR_WAVE_FORMAT_IEEE_FLOAT)
		analysis->format_name = ft_strdup("IEEE Float");
	else if (analysis->format_tag == DR_WAVE_FORMAT_ADPCM)
		analysis->format_name = ft_strdup("Microsoft ADPCM");
	else if (analysis->format_tag == DR_WAVE_FORMAT_DVI_ADPCM)
		analysis->format_name = ft_strdup("IMA ADPCM");
	else
		analysis->format_name = ft_strdup("Unknown/Other");
	if (analysis->channels == 1)
		analysis->channel_layout = ft_strdup("Mono");
	else if (analysis->channels == 2)
		analysis->channel_layout = ft_strdup("Stereo");
	else
		analysis->channel_layout = ft_strdup("Multi-channel");
	if (analysis->is_game_optimized)
		analysis->quality_rating = ft_strdup("Game Optimized ✅");
	else if (analysis->is_cd_quality)
		analysis->quality_rating = ft_strdup("CD Quality 🎵");
	else if (analysis->is_high_res)
		analysis->quality_rating = ft_strdup("High Resolution 🎯");
	else
		analysis->quality_rating = ft_strdup("Standard Quality ⚡");
}
