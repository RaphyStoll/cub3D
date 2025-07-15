#include "cub3d.h"

void increment_intensity(t_data *data)
{
	if (data->aa.config.intensity < 5)
		data->aa.config.intensity++;
	else 
		data->aa.config.intensity = 1;
}