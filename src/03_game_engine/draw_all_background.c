#include "cub3d.h"

#define START_POINT_CONFIG_X 0
#define START_POINT_CONFIG_Y 0
#define END_POINT_CONFIG_X 0
#define END_POINT_CONFIG_Y 0


#define START_POINT_SHORTCUTS_X 500
#define START_POINT_SHORTCUTS_Y 5
#define END_POINT_SHORTCUTS_X 500
#define END_POINT_SHORTCUTS_Y 5

static void draw_back_shortcuts(t_data *data);
static void draw_back_config(t_data *data);

void draw_all_background(t_data *data)
{
	draw_back_config(data);
	draw_back_shortcuts(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
}

static void draw_back_config(t_data *data)
{
	int color;
	double alpha;
	int i;
	int j;

	color = 0x404040;
	alpha = 0.80;
	i = START_POINT_CONFIG_X;
	while (i < END_POINT_CONFIG_X)
	{
		j = START_POINT_CONFIG_Y;
		while (j < END_POINT_CONFIG_Y)
		{
			pixel_put_blend(&data->img, (t_pixel) {
				i,
				j,
				color,
				alpha
			});
			j++;
		}
		i++;
	}
}

static void draw_back_shortcuts(t_data *data)
{
	(void)data;
	return ;
}