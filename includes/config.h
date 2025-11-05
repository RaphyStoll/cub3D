/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:15:04 by blucken           #+#    #+#             */
/*   Updated: 2025/11/05 14:56:42 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONFIG_H
# define CONFIG_H


//volume de toutes les sources audio en one shot
#ifndef VOLUME_MENU_SELECT_GAME
# define VOLUME_MENU_SELECT_GAME 1.0f
#endif

#ifndef VOLUME_MENU_SELECT_EXIT
# define VOLUME_MENU_SELECT_EXIT 0.5f
#endif

#ifndef VOLUME_MENU_SWITCH
# define VOLUME_MENU_SWITCH 1.0f
#endif

#ifndef VOLUME_P_FOOTSTEP
# define VOLUME_P_FOOTSTEP 1.0f
#endif

#ifndef VOLUME_CLOSING_DOOR
# define VOLUME_CLOSING_DOOR 1.0f
#endif

#ifndef VOLUME_OPENING_DOOR
# define VOLUME_OPENING_DOOR 1.0f
#endif

#ifndef VOLUME_GAME_OVER
# define VOLUME_GAME_OVER 1.0f
#endif

#ifndef VOLUME_MOB_FOOTSTEPS
# define VOLUME_MOB_FOOTSTEPS 1.0f
#endif

#ifndef VOLUME_MOB_CRY
# define VOLUME_MOB_CRY 0.05f
#endif

// timer du son d'exit 2977958 micro secondes exactement
// a varier pour moins long ou plus long
#ifndef SLEEP_EXIT
# define SLEEP_EXIT 2977958
#endif

//volume de toutes les sources audio en loop
#ifndef VOLUME_MENU
# define VOLUME_MENU 0.5f
#endif

#ifndef VOLUME_GAME_AMBIENT
# define VOLUME_GAME_AMBIENT 1.0f
#endif

#ifndef VOLUME_MENU_OPTION
# define VOLUME_MENU_OPTION 0.5f
#endif

// config global de l'audio
#ifndef MAX_AUDIO_SOURCES
# define MAX_AUDIO_SOURCES 64
#endif

#ifndef MAX_AUDIO_BUFFER
# define MAX_AUDIO_BUFFER 64
#endif


// macro de selection dans le menu
#ifndef UP
# define UP 0
#endif

#ifndef DOWN
# define DOWN 1
#endif

//----------

# ifndef WIN_WIDTH
#  define WIN_WIDTH 1600
# endif

# ifndef WIN_HEIGHT
#  define WIN_HEIGHT 1000
# endif

# ifndef MOVE_SPEED
#  define MOVE_SPEED 0.1
# endif

# ifndef ROT_SPEED
#  define ROT_SPEED 0.1
# endif

# ifndef MOUSE_SENSITIVITY
#  define MOUSE_SENSITIVITY 0.025
# endif

# ifndef TILE_SIZE
#  define TILE_SIZE 16
# endif

# ifndef SPRINT_FACTOR
#  define SPRINT_FACTOR 2
# endif

# ifndef RENDER_THREADS
#  define RENDER_THREADS 8
# endif

# define FPS_MAX 30
# define MAX_REFLECTIONS 10000
# define MIRROR_EPSILON 0.001

# define MAX_DOORS 50
# define BLUR_LOOKUP_SIZE 65536
# define BLUR_CACHE_SIZE 65536
# define BLUR_CACHE 1

# define AA_MERGE_MAX 30

# define MINIMAP_SCALE 15
# define MINIMAP_SIZE 256
# define MINIMAP_RADIUS 45
# define MINIMAP_TILE_MULTIPLIER 1.2
# define MINIMAP_FADE_RATIO 0.0 //base 0.7
# define MINIMAP_BASE_OPACITY 1.0
# define MINIMAP_INNER_OPACITY 1
# define PLAYER_COLOR 0xFFE0E0E0
# define MINIMAP_TILE_COLOR 0xFF990000
# define MINIMAP_WALL_COLOR 0x6F202020
# define MINIMAP_MIRROR_COLOR 0xFFFF8080
# define MINIMAP_DOOR_COLOR 0xFFFF22FF

# define GAME_OVER_PATH "assets/hospital/youdiegpt.xpm"
# define GAME_OVER_ENTER "assets/hospital/youaredead.xpm"
# define ENEMY_DEFAULT_HEIGHT 64
# define ENEMY_DEFAULT_WIDTH 64
# define ENEMY_Z_OFFSET 0
# define ENEMY_SCALE 1.0

# define DELTA_X 0
# define DELTA_Y 0
# define ENEMY_TYPE_SMALL 0.5
# define ENEMY_TYPE_NORMAL 1.0
# define ENEMY_TYPE_LARGE 1.5
# define ENEMY_TYPE_BOSS 2.0
# define ENTITY_TYPE_SPRITE 0
# define ENTITY_TYPE_ENEMY 1

# ifndef MAX_DOORS
#  define MAX_DOORS 50
# endif
# define DOOR_ANIM_STEP 0.08
# define DOOR_OPEN_SPEED 0.05
# define DOOR_OPEN_TIME 40
# define DOOR_CLOSE_DELAY 100
# define DOOR_TYPE_SLIDING 0
# define DOOR_TYPE_DOUBLE_HINGED 1
# define DEFAULT_DOOR_TYPE DOOR_TYPE_DOUBLE_HINGED
# define DOOR_TRANSPARENT_COLOR 0xFF00FF

# define SPRITE_2_TRANSPARENCY 0.75
# define SPRITE_3_TRANSPARENCY 0.25

//? FXAA - Paramètres de qualité
# define FXAA_THRESHOLD_DEFAULT		0.063f		// Sensibilité détection bords
# define FXAA_REDUCE_MIN_DEFAULT		(1.0f / 128.0f)	// Réduction minimale
# define FXAA_REDUCE_MULTI_DEFAULT	(1.0f / 8.0f)	// Multiplicateur
# define FXAA_SPAN_MAX_DEFAULT		8.0f		// Portée maximale

//? TAA - Paramètres de blend et jitter
# define TAA_ALPHA_DEFAULT			0.15f		// Facteur de mélange
# define TAA_JITTER_SCALE_DEFAULT	0.5f		// Amplitude

//? MSAA - Nombre d'échantillons
# define MSAA_SAMPLES_DEFAULT		2		// 2x ou 4x

//? AA général - Intensité configurable
# define AA_INTENSITY_DEFAULT		1.0f		// Intensité globale

#endif