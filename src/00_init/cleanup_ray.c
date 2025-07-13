#include "cub3d.h"
#include "types.h"
#include <stdlib.h>

void cleanup_ray(t_data *data)
{
	if (data->ray)
	{
		free(data->ray);
		data->ray = NULL;
	}
}
