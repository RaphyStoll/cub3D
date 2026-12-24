/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_taa.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	keep_in_range(t_data *data, int color, int x, int y);

// l'image precedente compte pour 85 %, sauf la ou la scene a change
void	perform_taa(t_data *data)
{
	t_taa *const	taa = &data->aa.config.taa;
	int				*old;
	int				x;
	int				y;

	if (!taa->history)
		taa->history = malloc(sizeof(int) * data->img.width * data->img.height);
	if (!taa->history)
		return ;
	copy_to_tmp(data);
	old = taa->history;
	y = -1;
	while (++y < data->img.height)
	{
		x = -1;
		while (++x < data->img.width)
		{
			if (!taa->first_frame)
				set_pixel_color(data, x, y, mix_colors(
						keep_in_range(data, *old, x, y),
						get_img_color(&data->aa.tmp_buf, x, y),
						taa->alpha * 256));
			*old++ = get_pixel_color(data, x, y);
		}
	}
	taa->first_frame = false;
	taa->frame_index++;
}

// borne l'ancienne couleur par celles des voisins : pas de trainee en bougeant
static int	keep_in_range(t_data *data, int color, int x, int y)
{
	t_img *const	src = &data->aa.tmp_buf;
	int				near[5];
	int				range[2];
	int				result;
	int				shift;

	near[0] = get_img_color(src, x, y);
	near[1] = get_img_color(src, x - (x > 0), y);
	near[2] = get_img_color(src, x + (x < src->width - 1), y);
	near[3] = get_img_color(src, x, y - (y > 0));
	near[4] = get_img_color(src, x, y + (y < src->height - 1));
	result = 0;
	shift = 24;
	while (shift > 0)
	{
		shift -= 8;
		color_range(near, shift, range);
		result |= (int)fmin(range[1], fmax(range[0], color >> shift & 0xFF))
			<< shift;
	}
	return (result);
}
