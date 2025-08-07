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

#include "dr_wav_analyser.h"
#include "../audio.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <string.h>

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
	analysis = malloc(sizeof(t_wav_analysis));
	if (!analysis)
		return (NULL);
	memset(analysis, 0, sizeof(t_wav_analysis));
	analysis->filename = strdup(filepath);
	if (!drwav_init_file(&wav, filepath, NULL))
	{
		ft_dprintf(2, "ERROR: Cannot open WAV file: %s\n", filepath);
		drwav_free_analysis(analysis);
		return (NULL);
	}
	if (!analyze_wav_properties(&wav, analysis))
	{
		drwav_uninit(&wav);
		drwav_free_analysis(analysis);
		return (NULL);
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
		analysis->duration_seconds = (double)analysis->total_frames /
			analysis->sample_rate;
	analysis->file_size_mb = (double)analysis->data_size_bytes /
		(1024.0 * 1024.0);
	if (analysis->sample_rate > 0 && analysis->channels > 0 &&
		analysis->bits_per_sample > 0)
		analysis->bitrate_kbps = (double)(analysis->sample_rate *
			analysis->channels * analysis->bits_per_sample) / 1000.0;
}

/**
 * @brief Evaluate gaming optimization and set flags
 * @param analysis Pointer to analysis structure
 */
static void	evaluate_gaming_optimization(t_wav_analysis *analysis)
{
	analysis->warning_count = 0;
	analysis->is_cd_quality = (analysis->sample_rate == 44100 &&
		analysis->bits_per_sample == 16 && analysis->channels == 2);
	analysis->is_high_res = (analysis->sample_rate >= 96000 ||
		analysis->bits_per_sample >= 24);
	if (analysis->file_size_mb > 5.0)
	{
		analysis->warnings[analysis->warning_count++] =
			strdup("File size > 5MB - Consider compression for gaming");
	}
	if (analysis->sample_rate > 48000)
	{
		analysis->warnings[analysis->warning_count++] =
			strdup("High sample rate may impact performance");
	}
	if (analysis->channels > 2)
	{
		analysis->warnings[analysis->warning_count++] =
			strdup("Multi-channel audio - Check OpenAL compatibility");
	}
	if (analysis->format_tag != DR_WAVE_FORMAT_PCM &&
		analysis->format_tag != DR_WAVE_FORMAT_IEEE_FLOAT)
	{
		analysis->warnings[analysis->warning_count++] =
			strdup("Compressed format - May require special handling");
		analysis->needs_conversion = true;
	}
	analysis->is_game_optimized = (analysis->file_size_mb <= 2.0 &&
		analysis->sample_rate <= 48000 && analysis->channels <= 2 &&
		analysis->format_tag == DR_WAVE_FORMAT_PCM);
}

/**
 * @brief Generate human-readable format descriptions
 * @param analysis Pointer to analysis structure
 */
static void	generate_format_descriptions(t_wav_analysis *analysis)
{
	if (analysis->format_tag == DR_WAVE_FORMAT_PCM)
		analysis->format_name = strdup("PCM (Uncompressed)");
	else if (analysis->format_tag == DR_WAVE_FORMAT_IEEE_FLOAT)
		analysis->format_name = strdup("IEEE Float");
	else if (analysis->format_tag == DR_WAVE_FORMAT_ADPCM)
		analysis->format_name = strdup("Microsoft ADPCM");
	else if (analysis->format_tag == DR_WAVE_FORMAT_DVI_ADPCM)
		analysis->format_name = strdup("IMA ADPCM");
	else
		analysis->format_name = strdup("Unknown/Other");
	if (analysis->channels == 1)
		analysis->channel_layout = strdup("Mono");
	else if (analysis->channels == 2)
		analysis->channel_layout = strdup("Stereo");
	else
		analysis->channel_layout = strdup("Multi-channel");
	if (analysis->is_game_optimized)
		analysis->quality_rating = strdup("Game Optimized ✅");
	else if (analysis->is_cd_quality)
		analysis->quality_rating = strdup("CD Quality 🎵");
	else if (analysis->is_high_res)
		analysis->quality_rating = strdup("High Resolution 🎯");
	else
		analysis->quality_rating = strdup("Standard Quality ⚡");
}

/**
 * @brief Print detailed analysis report to stdout
 * @param analysis Pointer to analysis structure
 */
void	drwav_print_analysis(const t_wav_analysis *analysis)
{
	int	i;

	if (!analysis)
		return ;
	ft_dprintf(1, "\n=== WAV File Analysis: %s ===\n", analysis->filename);
	ft_dprintf(1, "📊 Basic Properties:\n");
	ft_dprintf(1, "  Format: %s\n", analysis->format_name);
	ft_dprintf(1, "  Channels: %u (%s)\n", analysis->channels,
		analysis->channel_layout);
	ft_dprintf(1, "  Sample Rate: %u Hz\n", analysis->sample_rate);
	ft_dprintf(1, "  Bit Depth: %u bits\n", analysis->bits_per_sample);
	ft_dprintf(1, "  Duration: %.2f seconds\n", analysis->duration_seconds);
	ft_dprintf(1, "\n📈 Technical Details:\n");
	ft_dprintf(1, "  File Size: %.2f MB\n", analysis->file_size_mb);
	ft_dprintf(1, "  Bitrate: %.0f kbps\n", analysis->bitrate_kbps);
	ft_dprintf(1, "  Total Frames: %llu\n", analysis->total_frames);
	ft_dprintf(1, "  Data Size: %llu bytes\n", analysis->data_size_bytes);
	ft_dprintf(1, "\n🎮 Gaming Assessment:\n");
	ft_dprintf(1, "  Quality Rating: %s\n", analysis->quality_rating);
	ft_dprintf(1, "  Game Optimized: %s\n",
		analysis->is_game_optimized ? "✅ Yes" : "❌ No");
	ft_dprintf(1, "  Needs Conversion: %s\n",
		analysis->needs_conversion ? "⚠️ Yes" : "✅ No");
	if (analysis->warning_count > 0)
	{
		ft_dprintf(1, "\n⚠️ Warnings:\n");
		i = 0;
		while (i < analysis->warning_count)
		{
			ft_dprintf(1, "  • %s\n", analysis->warnings[i]);
			i++;
		}
	}
	ft_dprintf(1, "\n");
}

/**
 * @brief Print compact analysis summary
 * @param analysis Pointer to analysis structure
 */
void	drwav_print_summary(const t_wav_analysis *analysis)
{
	if (!analysis)
		return ;
	ft_dprintf(1, "📁 %s | %s | %ux%u@%uHz | %.1fMB | %s\n",
		analysis->filename, analysis->format_name, analysis->channels,
		analysis->bits_per_sample, analysis->sample_rate,
		analysis->file_size_mb, analysis->quality_rating);
}

/**
 * @brief Check if WAV file is optimized for gaming
 * @param analysis Pointer to analysis structure
 * @return true if optimized, false otherwise
 */
bool	drwav_is_game_ready(const t_wav_analysis *analysis)
{
	if (!analysis)
		return (false);
	return (analysis->is_game_optimized);
}

/**
 * @brief Analyze multiple WAV files and generate report
 * @param filepaths Array of file paths
 * @param count Number of files
 * @return true if all files analyzed successfully
 */
bool	drwav_analyze_collection(char **filepaths, int count)
{
	t_wav_analysis	*analysis;
	int				i;
	int				optimized_count;
	double			total_size;

	if (!filepaths || count <= 0)
		return (false);
	ft_dprintf(1, "\n🎵 === Audio Collection Analysis ===\n\n");
	optimized_count = 0;
	total_size = 0.0;
	i = 0;
	while (i < count)
	{
		analysis = drwav_analyze_file(filepaths[i]);
		if (analysis)
		{
			drwav_print_summary(analysis);
			if (analysis->is_game_optimized)
				optimized_count++;
			total_size += analysis->file_size_mb;
			drwav_free_analysis(analysis);
		}
		i++;
	}
	ft_dprintf(1, "\n📊 Collection Summary:\n");
	ft_dprintf(1, "  Total Files: %d\n", count);
	ft_dprintf(1, "  Game Optimized: %d/%d (%.1f%%)\n", optimized_count,
		count, (double)optimized_count / count * 100.0);
	ft_dprintf(1, "  Total Size: %.2f MB\n", total_size);
	ft_dprintf(1, "  Average Size: %.2f MB\n", total_size / count);
	return (true);
}

/**
 * @brief Free analysis structure and its allocated memory
 * @param analysis Pointer to analysis structure
 */
void	drwav_free_analysis(t_wav_analysis *analysis)
{
	int	i;

	if (!analysis)
		return ;
	if (analysis->filename)
		free(analysis->filename);
	if (analysis->format_name)
		free(analysis->format_name);
	if (analysis->channel_layout)
		free(analysis->channel_layout);
	if (analysis->quality_rating)
		free(analysis->quality_rating);
	i = 0;
	while (i < analysis->warning_count)
	{
		if (analysis->warnings[i])
			free(analysis->warnings[i]);
		i++;
	}
	free(analysis);
}
