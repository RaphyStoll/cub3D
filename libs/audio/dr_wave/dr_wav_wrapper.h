/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_wrapper.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 14:35:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/04 14:35:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DR_WAV_WRAPPER_H
# define DR_WAV_WRAPPER_H

# include <stdbool.h>
# ifdef __APPLE__
#  include <OpenAL/al.h>
# else
#  include <AL/al.h>
# endif

/**
 * @brief Load WAV file using dr_wav library
 * @param filepath Path to the WAV file
 * @param audio_data Pointer to store the loaded audio data
 * @param format Pointer to store the OpenAL format
 * @param frequency Pointer to store the sample rate
 * @param size Pointer to store the data size
 * @return true if successful, false otherwise
 */
bool	drwav_load_wav_file(const char *filepath, void **audio_data, 
						ALenum *format, ALsizei *frequency, ALsizei *size);

#endif
