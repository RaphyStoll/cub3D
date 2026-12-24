/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_aa_notice.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// nom de la methode choisie, deux secondes en haut de l'ecran
void	draw_aa_notice(t_data *data)
{
	const int	unit = fmax(1, WIN_HEIGHT / 180);
	char		text[50];
	int			width;

	if (data->aa.stats.notice_frames <= 0)
		return ;
	data->aa.stats.notice_frames--;
	if (data->aa.stats.too_slow)
		snprintf(text, sizeof(text), "TOO SLOW -> %s", aa_name(data));
	else
		snprintf(text, sizeof(text), "ANTIALIASING: %s", aa_name(data));
	width = text_width(text, unit) + 10 * unit;
	fill_rect(&data->img, (t_area){(WIN_WIDTH - width) / 2, 27 * unit, width,
		17 * unit}, 0x101018);
	draw_centered(&data->img, (t_text){WIN_WIDTH / 2, 32 * unit, unit,
		0xFFFFFF}, text);
}
