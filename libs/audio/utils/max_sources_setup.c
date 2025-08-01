#include "../audio.h"

void	max_sources_setup(t_audio_system *audio)
{
	int i;

	i = 0;
	while (i < audio->max_sources)
	{
		audio->sources[i].source_id = 0;
		audio->sources[i].in_use = false;
		audio->sources[i].playing = false;
		audio->sources[i].buffer_index = -1;
		i++;
	}
}