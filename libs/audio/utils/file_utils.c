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
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static bool	process_wav_file(FILE *file, t_buffer_data *buf_data);

/**
 * @brief Load WAV file and populate buffer data structure
 * @param buf_data Buffer data structure to populate
 * @return true if successful, false otherwise
 * 
 * Opens a WAV file and delegates processing to specialized functions.
 * Single responsibility: file opening and delegation.
 */
bool	file_load_wav_data(t_buffer_data *buf_data)
{
	FILE	*file;
	bool	success;

	if (!buf_data || !buf_data->file_path)
		return (false);
	file = fopen(buf_data->file_path, "rb");
	if (!file)
	{
		ft_dprintf(2, "Error: Cannot open audio file %s\n",
			buf_data->file_path);
		return (false);
	}
	success = process_wav_file(file, buf_data);
	fclose(file);
	return (success);
}

/**
 * @brief Process WAV file content and extract audio data
 * @param file Opened file pointer
 * @param buf_data Buffer data structure to populate
 * @return true if successful, false otherwise
 * 
 * Single responsibility: WAV processing and data extraction.
 */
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


