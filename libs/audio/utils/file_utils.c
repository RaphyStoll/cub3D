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
#include "dr_wav_wrapper.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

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
	void	*audio_data;
	ALenum	format;
	ALsizei	frequency;
	ALsizei	size;

	if (!buf_data || !buf_data->file_path)
		return (false);

	// Utiliser dr_wav pour charger le fichier
	if (!drwav_load_wav_file(buf_data->file_path, &audio_data, &format, &frequency, &size))
	{
		ft_dprintf(2, "Error: Failed to load WAV file with dr_wav: %s\n",
			buf_data->file_path);
		return (false);
	}

	// Remplir la structure buf_data
	buf_data->audio_data = audio_data;
	buf_data->format = format;
	buf_data->frequency = frequency;
	buf_data->size = size;

	ft_dprintf(1, "Successfully loaded %s using dr_wav\n", buf_data->file_path);
	return (true);
}


/**
 * @brief Process WAV file content and extract audio data
 * @param file Opened file pointer
 * @param buf_data Buffer data structure to populate
 * @return true if successful, false otherwise
 * 
 * Single responsibility: WAV processing and data extraction.
 */
/*
static bool	process_wav_file(FILE *file, t_buffer_data *buf_data)
{
	char			*file_data;
	size_t			file_size;
	t_wav_params	params;
	bool			result;

	// Obtenir la taille du fichier
	fseek(file, 0, SEEK_END);
	file_size = ftell(file);
	fseek(file, 0, SEEK_SET);
	
	// Allouer la mémoire pour tout le fichier
	file_data = malloc(file_size);
	if (!file_data)
	{
		ft_dprintf(2, "Error: Memory allocation failed for WAV file\n");
		return (false);
	}
	
	// Lire tout le fichier
	if (fread(file_data, 1, file_size, file) != file_size)
	{
		ft_dprintf(2, "Error: Failed to read WAV file\n");
		free(file_data);
		return (false);
	}
	
	// Parser le WAV avec la nouvelle fonction
	result = wav_validate_and_parse(file_data, file_size, &params);
	if (!result)
	{
		ft_dprintf(2, "Error: Invalid WAV format in %s\n",
			buf_data->file_path);
		free(file_data);
		return (false);
	}
	
	// Configurer les paramètres du buffer
	buf_data->size = params.data_size;
	buf_data->frequency = params.sample_rate;
	buf_data->format = params.format;
	
	// Allouer et copier les données audio
	buf_data->audio_data = malloc(params.data_size);
	if (!buf_data->audio_data)
	{
		ft_dprintf(2, "Error: Memory allocation failed for audio data\n");
		free(file_data);
		return (false);
	}
	
	// Copier les données audio depuis l'offset trouvé
	memcpy(buf_data->audio_data, file_data + params.data_offset, params.data_size);
	
	free(file_data);
	return (true);
}
*/