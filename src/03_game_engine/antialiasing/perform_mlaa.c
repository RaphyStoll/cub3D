/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perform_mlaa.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define MLAA_THRESHOLD 26
#define SMAA_THRESHOLD 13

static void	smooth_lines(t_data *data, t_mlaa m);
static bool	is_edge(const t_mlaa *m, const int *px);
static void	smooth_run(const t_mlaa *m, int start, int length);
static void	smooth_side(const t_mlaa *m, const int *at, int step, int length);

// chaque marche d'escalier est remplacee par une pente
void	perform_mlaa(t_data *data)
{
	copy_to_tmp(data);
	smooth_lines(data, (t_mlaa){.threshold = MLAA_THRESHOLD});
}

// comme MLAA, avec un seuil plus fin et sans les contours caches par un plus fort
void	perform_smaa(t_data *data)
{
	copy_to_tmp(data);
	smooth_lines(data, (t_mlaa){.threshold = SMAA_THRESHOLD, .local = true});
}

// d'abord les contours horizontaux, puis les verticaux
static void	smooth_lines(t_data *data, t_mlaa m)
{
	const int	row = data->img.line_length / sizeof(int);
	int			i;

	m.src = (int *)data->aa.tmp_buf.addr;
	m.dst = (int *)data->img.addr;
	m.along = 1;
	m.across = row;
	m.count = data->img.width;
	i = 0;
	while (++i < data->img.height - 2)
		smooth_run(&m, i * row, 0);
	m.along = row;
	m.across = 1;
	m.count = data->img.height;
	i = 0;
	while (++i < data->img.width - 2)
		smooth_run(&m, i, 0);
}

static bool	is_edge(const t_mlaa *m, const int *px)
{
	const int	center = get_luminance(px[0]);
	const int	next = get_luminance(px[m->across]);
	const int	diff = abs(center - next);

	if (diff <= m->threshold)
		return (false);
	return (!m->local
		|| (diff * 2 >= abs(center - get_luminance(px[-m->across]))
			&& diff * 2 >= abs(next - get_luminance(px[2 * m->across]))));
}

// suit une ligne et traite chaque contour continu qu'elle contient
static void	smooth_run(const t_mlaa *m, int start, int length)
{
	const int	*line = m->src + start;
	int			i;

	i = 0;
	while (++i < m->count - 1)
	{
		if (is_edge(m, line + i * m->along))
			length++;
		if (length && (i == m->count - 2
				|| !is_edge(m, line + (i + 1) * m->along)))
		{
			smooth_side(m, line + (i - length + 1) * m->along, m->along,
				length);
			smooth_side(m, line + i * m->along, -m->along, length);
			length = 0;
		}
	}
}

// le contour tourne a ce bout : la couleur d'en face deborde, de moins en moins
static void	smooth_side(const t_mlaa *m, const int *at, int step, int length)
{
	const int	luma[2] = {get_luminance(at[0]), get_luminance(at[m->across])};
	int			side;
	int			other;
	int			i;

	side = m->across;
	if (abs(get_luminance(at[-step]) - luma[0]) > m->threshold)
		side = 0;
	else if (abs(get_luminance(at[m->across - step]) - luma[1])
		<= m->threshold)
		return ;
	other = m->across - side;
	at -= step;
	i = -1;
	while (++i < length / 2)
	{
		at += step;
		m->dst[at - m->src + side] = mix_colors(m->dst[at - m->src + side],
				at[other], 128 - (2 * i + 1) * 128 / length);
	}
}
