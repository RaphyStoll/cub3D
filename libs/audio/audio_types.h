/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_types.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/08/26 00:55:33 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AUDIO_TYPES_H
# define AUDIO_TYPES_H

# include <stdbool.h>

#  include "AL/al.h"
#  include "AL/alc.h"

typedef struct s_pcm_stats
{
	long    minv;
	long    maxv;
	long    acc;
	int     limit;
}   t_pcm_stats;


// Sound buffer structure
typedef struct s_sound_buffer
{
	ALuint		buffer_id;
	bool		in_use;
	bool		loaded;
	char		*file_path;
}				t_sound_buffer;

// Sound source structure
typedef struct s_sound_source
{
	ALuint		source_id;
	bool		in_use;
	bool		is_3d;
	bool		playing;
	bool		looping;
	int			buffer_index;
	float		x;
	float		y;
	float		z;
	float		volume;
	float		pitch;
}				t_sound_source;

typedef struct s_sources
{
	int		source_index;
	float	x;
	float	y;
	float	z;
	float	volume;
	float	pitch;
	bool	looping;
	bool	playing;

}	t_sources;

// WAV file parameters structure for consolidating variables
typedef struct s_wav_params
{
	int		channels;
	int		sample_rate;
	int		bits_per_sample;
	int		data_size;
	int		data_offset;
	int		format;
}	t_wav_params;

// Buffer data structure for consolidating buffer operations
typedef struct s_buffer_data
{
	ALuint		buffer_id;
	char		*audio_data;
	char		*file_path;
	int			size;
	int			frequency;
	int			format;
}	t_buffer_data;

// Main audio system structure
typedef struct s_audio_system
{
	// OpenAL context
	ALCdevice		*device;
	ALCcontext		*context;
	// Audio resources
	t_sound_buffer	*buffers;
	t_sound_source	*sources;
	// Counts and limits
	int				max_buffers;
	int				max_sources;
	int				buffer_count;
	int				source_count;
	// Global settings
	float			master_volume;
	bool			enabled;
	bool			initialized;
	t_sources		*src;
}					t_audio_system;

#endif