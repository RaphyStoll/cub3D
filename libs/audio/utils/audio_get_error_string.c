/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+            */
/*   Created: 2025/08/01 23:06:00 by raphalme         #+#    #+#             */
/*   Updated: 2025/08/01 23:06:00 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "audio.h"
#include <stdio.h>
#include <string.h>

static const char	*get_openal_error_description(ALenum error);
static void			print_openal_info(void);
static bool			check_openal_extension(const char *extension);
static void	log_audio_operation(const char *operation, bool success);
/**
 * @brief Get a human-readable string for an OpenAL error code
 * @param error OpenAL error code
 * @return String description of the error
 * 
 * Converts OpenAL error codes into readable error messages
 * for debugging and error reporting purposes.
 */
const char	*audio_get_error_string(ALenum error)
{
	const char	*description;

	description = get_openal_error_description(error);
	if (description)
		return (description);
	print_openal_info();
	log_audio_operation("Error string lookup", false);
	return ("Unknown OpenAL error");
}

/**
 * @brief Get detailed description for specific OpenAL errors
 * @param error OpenAL error code
 * @return Error description string or NULL if unknown
 */
static const char	*get_openal_error_description(ALenum error)
{
	if (error == AL_NO_ERROR)
		return ("No error");
	else if (error == AL_INVALID_NAME)
		return ("Invalid name parameter");
	else if (error == AL_INVALID_ENUM)
		return ("Invalid enum parameter");
	else if (error == AL_INVALID_VALUE)
		return ("Invalid value parameter");
	else if (error == AL_INVALID_OPERATION)
		return ("Invalid operation");
	else if (error == AL_OUT_OF_MEMORY)
		return ("Out of memory");
	return (NULL);
}

/**
 * @brief Print OpenAL implementation information
 */
static void	print_openal_info(void)
{
	printf("OpenAL Vendor: %s\n", alGetString(AL_VENDOR));
	printf("OpenAL Version: %s\n", alGetString(AL_VERSION));
	printf("OpenAL Renderer: %s\n", alGetString(AL_RENDERER));
	if (check_openal_extension("AL_EXT_float32"))
		printf("Float32 extension: Available\n");
	else
		printf("Float32 extension: Not available\n");
}

/**
 * @brief Check if an OpenAL extension is available
 * @param extension Extension name to check
 * @return true if available, false otherwise
 */
static bool	check_openal_extension(const char *extension)
{
	const char	*extensions;
	const char	*found;

	extensions = alGetString(AL_EXTENSIONS);
	if (!extensions)
		return (false);
	found = ft_strnstr(extensions, extension, strlen(extensions));
	return (found != NULL);
}

/**
 * @brief Log an audio operation result
 * @param operation Description of the operation
 * @param success Whether the operation succeeded
 */
static void	log_audio_operation(const char *operation, bool success)
{
	if (success)
		printf("Audio: %s - SUCCESS\n", operation);
	else
		printf("Audio: %s - FAILED\n", operation);
}
