/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_string.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:55:28 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:34:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_STRING_H
# define ERROR_STRING_H

# define ERROR_DEBUG_INIT "Warning: Failed to initialize debug system\n"
# define ERROR_ARGS "Error: Invalid number of arguments\n"
# define ERROR_MLX_INIT "Failed to initialize MLX\n"
# define ERROR_MLX_WINDOW "Failed to create window\n"
# define ERROR_MLX_FIRST_IMAGE "Failed to create initial image\n"
# define ERROR_MALLOC "Critical error: malloc failed\n"
# define ERROR_MAP_PARSING "Failed to parse map file\n"
# define ERROR_INVALID_IDENTIFIER "Invalid identifier in map configuration\n"
# define ERROR_MISSING_CONFIG "Missing required map configuration\n"
# define ERROR_COLOR_FMT "Error: Invalid color format, expected 'R,G,B'\n"
# define ERROR_COLOR_VALUE "Error: Color values must be between 0 and 255\n"
# define ERROR_MAP_DATA "Error: No map data found\n"
# define ERROR_OPEN "Error: open"
# define ERROR_MAP_INV \
	"Error: Invalid map grid - player position not found or map validation failed\n"
# define ERROR_SPRITE_PROCESS "Error: Failed to process sprites\n"
# define ERROR_MAP_INIT "Error: Map grid not initialized\n"
# define ERROR_TEXTURES_LOAD "Error: Failed to load one or more textures\n"
# define ERROR_MAP_VALID "Error: No valid map section found after configuration\n"
# define ERROR_PATH_EMPTY "Error: Empty texture path\n"

#endif