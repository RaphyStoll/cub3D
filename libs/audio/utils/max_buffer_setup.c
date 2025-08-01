#include "../audio.h"
#include <stdlib.h>

void	max_buffer_setup(t_audio_system *audio)
{
	int i = 0;

	while (i < audio->max_buffers)
	{
		audio->buffers[i].buffer_id = 0;
		audio->buffers[i].loaded = false;
		audio->buffers[i].in_use = false;
		audio->buffers[i].file_path = NULL;
		i++;
	}
}