/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_utils.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 23:59:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/02 23:59:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AUDIO_UTILS_H
# define AUDIO_UTILS_H

# include "audio_types.h"

// WAV utilities
bool	wav_validate_and_parse(char *data, size_t data_size,
			t_wav_params *params);

// Buffer utilities  
int		buffer_find_free_slot(t_audio_system *audio);
bool	buffer_create_and_populate(t_buffer_data *buf_data);
void	buffer_store_and_finalize(t_audio_system *audio, int slot,
			t_buffer_data *buf_data);

// File utilities
bool	file_load_wav_data(t_buffer_data *buf_data);

#endif
