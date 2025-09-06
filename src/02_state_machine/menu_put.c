/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_put.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 16:10:00 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/07 00:36:18 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	draw_img(t_data *data, t_img *img, int x, int y)
{
	if (!data || !data->mlx || !data->win || !img || !img->img)
		return (false);
	mlx_put_image_to_window(data->mlx, data->win, img->img, x, y);
	return (true);
}

// Fonction pour redessiner le menu dans le nouvel état
bool	update_menu_display(t_data *data, int new_state)
{
	if (!data)
		return (false);

	// Redessiner le background complet une seule fois
	put_menu_background(data);
	put_menu_title(data);

	// Dessiner tous les boutons dans leur état correct
	if (new_state == START_HOVER)
		put_menu_start_button_hover(data);
	else
		put_menu_start_button(data);

	if (new_state == OPTION_HOVER)
		put_menu_option_button_hover(data);
	else
		put_menu_option_button(data);

	if (new_state == EXIT_HOVER)
		put_menu_exit_button_hover(data);
	else
		put_menu_exit_button(data);

	return (true);
}

// Version optimisée qui ne redessine que les boutons qui changent
bool	update_menu_display_optimized(t_data *data, int old_state, int new_state)
{
	if (!data || old_state == new_state)
		return (false);

	// Redessiner seulement les boutons qui changent
	if (old_state == START_HOVER || new_state == START_HOVER)
	{
		if (new_state == START_HOVER)
			put_menu_start_button_hover(data);
		else
			put_menu_start_button(data);
	}

	if (old_state == OPTION_HOVER || new_state == OPTION_HOVER)
	{
		if (new_state == OPTION_HOVER)
			put_menu_option_button_hover(data);
		else
			put_menu_option_button(data);
	}

	if (old_state == EXIT_HOVER || new_state == EXIT_HOVER)
	{
		if (new_state == EXIT_HOVER)
			put_menu_exit_button_hover(data);
		else
			put_menu_exit_button(data);
	}

	return (true);
}

bool	put_menu_background(t_data *data)
{
	return (draw_img(data, &data->menu.background,
		data->menu.bg_x, data->menu.bg_y));
}

bool	put_menu_title(t_data *data)
{
	return (draw_img(data, &data->menu.title,
		data->menu.title_x, data->menu.title_y));
}

bool	put_menu_start_button(t_data *data)
{
	return (draw_img(data, &data->menu.start_button,
		data->menu.start_x, data->menu.start_y));
}

bool	put_menu_start_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.start_button_hover,
		data->menu.start_x, data->menu.start_y));
}

bool	put_menu_option_button(t_data *data)
{
	return (draw_img(data, &data->menu.option_button,
		data->menu.option_x, data->menu.option_y));
}

bool	put_menu_option_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.option_button_hover,
		data->menu.option_x, data->menu.option_y));
}

bool	put_menu_exit_button(t_data *data)
{
	return (draw_img(data, &data->menu.exit_button,
		data->menu.exit_x, data->menu.exit_y));
}

bool	put_menu_exit_button_hover(t_data *data)
{
	return (draw_img(data, &data->menu.exit_button_hover,
		data->menu.exit_x, data->menu.exit_y));
}
