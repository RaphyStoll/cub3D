/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:10:31 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 22:40:50 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AUDIO_H
# define AUDIO_H

# include "audio_types.h"
# include "../libft/includes/libft.h"
# include "../libft/includes/ft_debug.h"
# include "../libft/includes/ft_snprintf.h"
# include <stdbool.h>

bool		audio_init(t_audio_system *audio, int max_buffers, int max_sources,
				const char *device_name);
void		audio_cleanup(t_audio_system *audio);
int			audio_load_sound(t_audio_system *audio, const char *file_path);
void		audio_unload_sound(t_audio_system *audio, int buffer_index);
void		audio_unload_all_sounds(t_audio_system *audio);
int			audio_create_source(t_audio_system *audio, int buffer_index,
				bool is_3d);
bool		audio_play_source(t_audio_system *audio);
int			audio_stop_all_sources(t_audio_system *audio);
bool		audio_stop_source(t_audio_system *audio, int source_index);
bool		audio_stop_source_by_id(t_audio_system *audio, ALuint source_id);
const char	*audio_get_error_string(ALenum error);
void		max_buffer_setup(t_audio_system *audio);
void		max_sources_setup(t_audio_system *audio);
bool		wav_validate_and_parse(char *data, size_t data_size,
				t_wav_params *params);
int			buffer_find_free_slot(t_audio_system *audio);
bool		buffer_create_and_populate(t_buffer_data *buf_data);
bool		file_load_wav_data(t_buffer_data *buf_data);
void		debug_dump_pcm16(const t_buffer_data *buf_data);
bool		allocate_buffer_memory(t_buffer_data *buf_data);
void		cleanup_buffer_data(t_buffer_data *buf_data);
bool		create_openal_buffer(t_buffer_data *buf_data);

#endif
