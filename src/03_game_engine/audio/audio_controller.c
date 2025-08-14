#include "cub3d.h"

static void	check_intro_music(t_data *data);
static void	check_movement_sounds(t_data *data);
static void	check_ambient_sounds(t_data *data);
static void	check_game_events(t_data *data);

int	game_audio_controller(t_data *data)
{
	if (!data || !data->audio_initialized)
		return (false);
	
	check_intro_music(data);
	check_movement_sounds(data);
	check_ambient_sounds(data);
	check_game_events(data);
	return (true);
}

void	game_check_intro_music(t_data *data)
{
	check_intro_music(data);
}

int	game_toggle_all_sounds(t_data *data)
{
	static bool	sounds_enabled = true;
	
	if (!data || !data->audio_initialized)
		return (false);
	
	if (sounds_enabled)
	{
		audio_stop_all_sources(&data->audio_system);
		printf_debug("All sounds stopped (P key pressed)\n");
		sounds_enabled = false;
	}
	else
	{
		game_start_intro_music(data);
		printf_debug("Sounds re-enabled (P key pressed)\n");
		sounds_enabled = true;
	}
	return (true);
}

static void	check_intro_music(t_data *data)
{
	if (data->intro_sound_id >= 0)
	{
		if (!data->audio_system.src || !data->audio_system.src->playing)
		{
			game_start_intro_music(data);
			printf_debug("Auto-starting intro music\n");
		}
	}
}

static void	check_movement_sounds(t_data *data)
{
	static double	last_x = 0.0;
	static double	last_y = 0.0;
	double			movement_threshold = 0.05;
	
	if (fabs(data->player.pos_x - last_x) > movement_threshold || 
		fabs(data->player.pos_y - last_y) > movement_threshold)
	{
		printf_debug("Player movement detected - footsteps would play here\n");
		last_x = data->player.pos_x;
		last_y = data->player.pos_y;
	}
}

static void	check_ambient_sounds(t_data *data)
{
	static time_t	last_ambient_check = 0;
	time_t			current_time = get_time_in_ms();
	
	(void)data;
	if (current_time - last_ambient_check > 5000)
	{
		printf_debug("Ambient sound check - wind/atmosphere would play here\n");
		last_ambient_check = current_time;
	}
}

static void	check_game_events(t_data *data)
{
	if (data->enemies && data->enemy_count > 0)
		printf_debug("Enemies detected - combat music would trigger here\n");
}
