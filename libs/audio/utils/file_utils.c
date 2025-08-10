/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 23:59:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/02 23:59:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include "../dr_wave/my_dr_wav.h"
#include "../dr_wave/macro.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static void	analys(t_buffer_data *buf_data);
static void	setup_buf_data(t_buffer_data *buf_data, const t_wav_buffer *w);

/**
 * @brief Load WAV file and populate buffer data structure using dr_wav
 * @param buf_data Buffer data structure to populate
 * @return true if successful, false otherwise
 * 
 * Uses the robust dr_wav library to handle WAV file loading.
 * Replaces the custom WAV parsing with a proven solution.
 */
bool	file_load_wav_data(t_buffer_data *buf_data)
{
	t_wav_buffer	wbuf;

	if (!buf_data || !buf_data->file_path)
		return (false);
	if (!drwav_load_wav_file(buf_data->file_path, &wbuf))
	{
		ft_dprintf(2, "Error: Failed to load WAV file with dr_wav: %s\n",
			buf_data->file_path);
		return (false);
	}
	setup_buf_data(buf_data, &wbuf);
	if (ANALYS_ENABLE)
		analys(buf_data);
	if (AUDIO_DEBUG)
		ft_dprintf(1, "Successfully loaded %s using dr_wav\n",
			buf_data->file_path);
	return (true);
}

static void	setup_buf_data(t_buffer_data *buf_data, const t_wav_buffer *w)
{
	buf_data->audio_data = w->data;
	buf_data->format = w->format;
	buf_data->frequency = w->frequency;
	buf_data->size = w->size;
}

static void	analys(t_buffer_data *buf_data)
{
	t_wav_analysis	*analysis;

	analysis = drwav_analyze_file(buf_data->file_path);
	if (analysis)
	{
		drwav_print_analysis(analysis);
		drwav_is_game_ready(analysis);
		drwav_free_analysis(analysis);
	}
}
