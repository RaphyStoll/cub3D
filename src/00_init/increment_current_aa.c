#include "cub3d.h"

void	increment_current_aa(t_data *data)
{
	data->aa.stats.current_algo += 1;
	if (data->aa.stats.current_algo == AA_OVERFLOW)
		data->aa.stats.current_algo = 0;
}