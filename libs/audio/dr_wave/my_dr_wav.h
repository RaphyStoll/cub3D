/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_dr_wav.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:01:49 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/08 13:52:05 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MY_DR_WAV_H
# define MY_DR_WAV_H

# ifndef DRWAV_ENABLE_ANALYZER
#  define DRWAV_ENABLE_ANALYZER 0
# endif

# ifdef __APPLE__
#  include <OpenAL/al.h>
# else
#  include <AL/al.h>
# endif

# include "dr_wav.h"
# include <stdbool.h>
# include "../../../includes/colors.h"
# include "../../libft/includes/libft.h"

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


typedef struct s_wav_buffer
{
	void	*data;
	ALenum	format;
	ALsizei	frequency;
	ALsizei	size;
} t_wav_buffer;


bool	drwav_load_wav_file(const char *filepath, t_wav_buffer *out);

//analyser
bool	drwav_analyze_collection(char **filepaths, int count);
bool	drwav_is_game_ready(const t_wav_analysis *analysis);
t_wav_analysis	*drwav_analyze_file(const char *filepath);
void	drwav_print_summary(const t_wav_analysis *analysis);
void	drwav_free_analysis(t_wav_analysis *analysis);
void check_quality(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues);
void	check_bit_depth(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues);
void checks_channels(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues);
void check_duration(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues);
void check_file_size(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues);
void	drwav_print_analysis(const t_wav_analysis *analysis);

#endif
