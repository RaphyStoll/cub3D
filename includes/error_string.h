/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_string.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:45:41 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 17:46:43 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_STRING_H
# define ERROR_STRING_H

# define ERROR_DEBUG_INIT "Warning: Failed to initialize debug system\n"
# define ERROR_ARGS "Error: Invalid number of arguments\nUsage: %s <map.cub>\n"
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
# define ERROR_MAP_INV "Error: Invalid map grid - player position \
	not found or map validation failed\n"
# define ERROR_SPRITE_PROCESS "Error: Failed to process sprites\n"
# define ERROR_MAP_INIT "Error: Map grid not initialized\n"
# define ERROR_TEXTURES_LOAD "Error: Failed to load one or more textures\n"
# define ERROR_MAP_VALID "Error: No valid map section found \
	after configuration\n"
# define ERROR_PATH_EMPTY "Error: Empty texture path\n"
# define ERROR_INVALID_CHAR "Error: Invalid character (ASCII %d) \
	found at line %d, position %d\n "
# define ERROR_TOO_MANY_SPRITE "Error: Too many sprite configurations (max 8)\n"
# define ERROR_DUP_FLOOR "Error: Duplicate floor definition\n"
# define ERROR_DUP_CEILING "Error: Duplicate ceiling definition\n"
# define ERROR_INVALID_CONTENT "Error: Invalid content found \
	after map at line %d : %s "
# define ERROR_MULTIPLE_PLAYER "Error: Multiple players found in map\n"
# define ERROR_CUB "Error: Invalid map file extension (must be .cub)\n"
# define ERROR_CONFIG_MAP_DATA "Error: Configuration found after map data\n"
# define ERROR_MAP_WALLS "Error: Map is not properly enclosed by walls\n"
# define ERROR_DUP_TEXTURE "Error: Duplicate texture definition: %s\n"
# define ERROR_XPM "Error: Texture must have .xpm extension: %s\n"
# define ERROR_DATA_ADD "Error: Failed to get data address for texture '%s'\n"
# define ERROR_LOAD_TEX "Error: Failed to load texture '%s'\n"
# define ERROR_MAP_RENDERING "Failed to Render map\n"
# define ERROR_C_COLOR_MISS "Error: Ceiling color or texture \
	definition missing\n"
# define ERROR_F_COLOR_MISS "Error: Floor color or texture definition missing\n"
#endif

			// safe_free((void **)&line);