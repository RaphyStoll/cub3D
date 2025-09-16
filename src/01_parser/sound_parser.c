/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 09:54:23 by blucken           #+#    #+#             */
/*   Updated: 2025/09/16 09:54:36 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	game_without_sound(t_data *data);
static void	game_with_sound(t_data *data);
static void print_tree_next(void);
static void	sound_tuto(void);

int	parse_sound(t_data *data)
{
	printf_debug("\n\n=== PARSE SOUND FILE ===\n");
	data->sounds.sound_enable = -1;
	if (!extract_sound_data(data) && data->sounds.sound_enable == -1)
		return (ft_dprintf(STDERR_FILENO, ERROR_SOUND_PARSING), 1);
	if (data->sounds.sound_enable)
		game_with_sound(data);
	else
		game_without_sound(data);
	return (0);
}

static void	game_with_sound(t_data *data)
{
	print_debug("[DEBUG] sound enable ...\n");
	if (!game_audio_init(data))
	{
		print_debug("Error: audio init failed, disabling sounds\n");
		game_without_sound(data);
		return ;
	}
	if (!load_all_sounds(data))
	{
		print_debug("Error: loading sounds failed, disabling sounds\n");
		game_without_sound(data);
		return ;
	}
}

static void	game_without_sound(t_data *data)
{
	sound_tuto();
	data->sounds.path = NULL;
	data->sounds.ambient = 0;
	data->sounds.menu = 0;
	data->sounds.game_over = 0;
	data->sounds.door_closing = 0;
	data->sounds.door_opening = 0;
	data->sounds.p_footsteps = 0;
	data->sounds.p_breathing_slow = 0;
	data->sounds.p_breathing_medium = 0;
	data->sounds.p_breathing_fast = 0;
	data->sounds.p_heart = 0;
	data->sounds.m_footsteps = 0;
	data->sounds.m_voices = 0;
	data->audio_initialized = false;
}

static void	sound_tuto(void)
{
	printf_debug("[DEBUG] sound disable ...\n");
	printf_debug("For a better experience, please enable sound.\n");
	printf_debug("For it add 'A' in your map file \n");
	printf_debug("A = folder path to sound files whit all sound\n");
	printf_debug("Ex: A ./assets/sounds/test\n");
	printf_debug("pleas respect this tree:\n");
	printf_debug(".\n");
	printf_debug("├── door\n");
	printf_debug("│   ├── Close_door.wav\n");
	printf_debug("│   └── Open_door.wav\n");
	printf_debug("├── Env.wav\n");
	printf_debug("├── Game_over.wav\n");
	printf_debug("├── Menu_effect.wav\n");
	printf_debug("├── Menu_exit.wav\n");
	printf_debug("├── Menu_option.wav\n");
	printf_debug("├── Menu_start_game.wav\n");
	printf_debug("├── Menu.wav\n");
	printf_debug("├── mob\n");
	printf_debug("│   ├── Mob_footsteps.wav\n");
	printf_debug("│   └── Mob_voice.wav\n");
	print_tree_next();
}

static void	print_tree_next(void)
{
	printf_debug("└── player\n");
	printf_debug("    ├── Breating_fast.wav\n");
    printf_debug("    ├── Breating_medium.wav\n");
    printf_debug("    ├── Breating_slow.wav\n");
    printf_debug("    ├── footsteps\n");
    printf_debug("    │   ├── Player_footsteps_1.wav\n");
    printf_debug("    │   ├── Player_footsteps_2.wav\n");
    printf_debug("    │   ├── Player_footsteps_3.wav\n");
    printf_debug("    │   ├── Player_footsteps_4.wav\n");
    printf_debug("    │   ├── Player_footsteps_5.wav\n");
    printf_debug("    │   ├── Player_footsteps_6.wav\n");
    printf_debug("    │   ├── Player_footsteps_7.wav\n");
    printf_debug("    │   └── Player_footsteps_8.wav\n");
    printf_debug("    ├── Heart.wav\n");
    printf_debug("    └── Wall_collision.wav\n");
}
