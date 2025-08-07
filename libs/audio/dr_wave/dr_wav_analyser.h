/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_analyser.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:35:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/07 14:35:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DR_WAV_ANALYSER_H
# define DR_WAV_ANALYSER_H

# include <stdbool.h>
# include "dr_wav.h"

/**
 * @brief Structure containing WAV file analysis results
 */
typedef struct s_wav_analysis
{
	// Basic audio properties
	char			*filename;
	drwav_uint32	sample_rate;
	drwav_uint16	channels;
	drwav_uint16	bits_per_sample;
	drwav_uint16	format_tag;
	drwav_uint64	total_frames;
	drwav_uint64	data_size_bytes;
	
	// Calculated properties
	double			duration_seconds;
	double			file_size_mb;
	double			bitrate_kbps;
	
	// Gaming optimization flags
	bool			is_game_optimized;
	bool			is_cd_quality;
	bool			is_high_res;
	bool			needs_conversion;
	
	// Format descriptions
	char			*format_name;
	char			*channel_layout;
	char			*quality_rating;
	
	// Performance warnings
	char			*warnings[8];
	int				warning_count;
}	t_wav_analysis;

/**
 * @brief Analyze a WAV file and return detailed information
 * @param filepath Path to the WAV file to analyze
 * @return Pointer to analysis structure, NULL on error
 */
t_wav_analysis	*drwav_analyze_file(const char *filepath);

/**
 * @brief Print detailed analysis report to stdout
 * @param analysis Pointer to analysis structure
 */
void			drwav_print_analysis(const t_wav_analysis *analysis);

/**
 * @brief Print compact analysis summary
 * @param analysis Pointer to analysis structure
 */
void			drwav_print_summary(const t_wav_analysis *analysis);

/**
 * @brief Check if WAV file is optimized for gaming
 * @param analysis Pointer to analysis structure
 * @return true if optimized, false otherwise
 */
bool			drwav_is_game_ready(const t_wav_analysis *analysis);

/**
 * @brief Analyze multiple WAV files and generate report
 * @param filepaths Array of file paths
 * @param count Number of files
 * @return true if all files analyzed successfully
 */
bool			drwav_analyze_collection(char **filepaths, int count);

/**
 * @brief Free analysis structure and its allocated memory
 * @param analysis Pointer to analysis structure
 */
void			drwav_free_analysis(t_wav_analysis *analysis);

#endif
