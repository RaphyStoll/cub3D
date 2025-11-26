/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_menu_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 14:51:15 by raphalme          #+#    #+#             */
/*   Updated: 2025/11/19 15:57:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define TEXT_LINE_HEIGHT 20	 // Hauteur du fond de texte en pixels
#define TEXT_MAX_CHARS 100 // limite de caractères pour le texte (si non depasserai le carrer)
#define CHAR_WIDTH 7  // Largeur approximative d'un caractère en pixels

// Dessine un rectangle semi-transparent pour une ligne de texte
void draw_text_line_background(t_data *data, int x, int y, int text_length)
{
	int i;
	int j;
	int width;
	int color;
	double alpha;

	color = 0x404040;
	alpha = 0.50;
	width = text_length * CHAR_WIDTH;
	i = 0;
	while (i < TEXT_LINE_HEIGHT)
	{
		j = 0;
		while (j < width)
		{
			pixel_put_blend(&data->img, (t_pixel){
				x - 5 + j,
				y - 15 + i,
				color,
				alpha
			});
			j++;
		}
		i++;
	}
}

// Fonction helper pour dessiner texte avec fond
void draw_text_with_background(t_data *data, int x, int y, char *text)
{
	int text_len;

	text_len = ft_strlen(text);
	if (text_len > TEXT_MAX_CHARS)
		text_len = TEXT_MAX_CHARS;
	draw_text_line_background(data, x, y, text_len);
	mlx_string_put(data->mlx, data->win, x, y, 0xFFFFFF, text);
}
