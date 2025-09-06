#include "cub3d.h"

void	start_menu(t_data *data)
{
	if (!data || !data->mlx || !data->win)
		return;
	put_menu_background(data);
	put_menu_title(data);
	put_menu_start_button(data);
	put_menu_option_button(data);
	put_menu_exit_button(data);
}