/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aa_passes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	resolve_pixel(t_data *data, int x, int y, int color);
static int	similar_neighbours(t_img *img, int x, int y, int center);
static bool	is_far(int a, int b);

int	aa_passes(t_data *data)
{
	const t_aa_type	type = data->aa.stats.current_algo;

	if (!data->aa.config.enabled)
		return (1);
	if (type == MSAA_4X || type == SSAA_2X)
		return (4);
	if (type == FSAA || type == MSAA_2X || type == CSAA)
		return (2);
	return (1);
}

// decalage X,Y de la camera pour cette passe, en pixels ; TAA en change a chaque image
const float	*aa_offset(t_data *data, int pass)
{
	static const float	two[2][2] = {{-0.25, -0.25}, {0.25, 0.25}};
	static const float	grid[4][2] = {{-0.25, -0.25}, {0.25, 0.25},
	{0.25, -0.25}, {-0.25, 0.25}};
	static const float	rotated[4][2] = {{-0.125, -0.375}, {0.125, 0.375},
	{0.375, -0.125}, {-0.375, 0.125}};
	const t_aa_type		type = data->aa.stats.current_algo;

	if (!data->aa.config.enabled)
		return (NULL);
	if (type == TAA)
		return (grid[data->aa.config.taa.frame_index % 4]);
	if (type == SSAA_2X)
		return (grid[pass]);
	if (type == MSAA_4X)
		return (rotated[pass]);
	if (type == FSAA || type == MSAA_2X || type == CSAA)
		return (two[pass]);
	return (NULL);
}

// tmp_buf garde la premiere passe : MSAA et CSAA ne la changent qu'aux contours
void	resolve_passes(t_data *data, int passes)
{
	const unsigned int	*sum = data->aa.sum;
	int					color;
	int					x;
	int					y;

	y = -1;
	while (sum && ++y < data->img.height)
	{
		x = -1;
		while (++x < data->img.width)
		{
			color = create_rgb((*sum >> 20) / passes,
					(*sum >> 10 & 0x3FF) / passes, (*sum & 0x3FF) / passes);
			sum++;
			set_pixel_color(data, x, y, resolve_pixel(data, x, y, color));
		}
	}
}

static int	resolve_pixel(t_data *data, int x, int y, int color)
{
	const t_aa_type	type = data->aa.stats.current_algo;
	const int		center = get_img_color(&data->aa.tmp_buf, x, y);

	if (type == SSAA_2X || type == FSAA)
		return (color);
	if (!is_far(center, color))
		return (center);
	if (type != CSAA)
		return (color);
	return (mix_colors(color, center,
			similar_neighbours(&data->aa.tmp_buf, x, y, center) * 32));
}

// part du pixel couverte par sa propre surface, sur 8 voisins
static int	similar_neighbours(t_img *img, int x, int y, int center)
{
	int	same;
	int	i;

	same = 0;
	i = -1;
	while (++i < 9)
		if (i != 4 && !is_far(center,
				get_img_color(img, x + i % 3 - 1, y + i / 3 - 1)))
			same++;
	return (same);
}

static bool	is_far(int a, int b)
{
	return (abs((a >> 16 & 0xFF) - (b >> 16 & 0xFF)) > AA_MERGE_MAX / 3
		|| abs((a >> 8 & 0xFF) - (b >> 8 & 0xFF)) > AA_MERGE_MAX / 3
		|| abs((a & 0xFF) - (b & 0xFF)) > AA_MERGE_MAX / 3);
}
