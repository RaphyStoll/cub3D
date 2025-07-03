#include "cub3d.h"

bool	rendering(t_data *data)
{
	data->render_mode = 1; // provisoire
	if (data->render_mode == MODE_2D)
	{
		if (render_debug_2d(data))
			return (false);
	}
	else if (data->render_mode == MODE_3D)
	{
		if (render_3d(data))
			return (false);
	}
	else if (data->render_mode == MODE_HYBRID)
	{
		if (render_hybrid(data))
			return (false);
	}
	return (true);
}