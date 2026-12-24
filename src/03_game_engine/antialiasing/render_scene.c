/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_scene.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:54:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/12 02:02:17 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_pass(t_data *data, int pass);
static void	add_pass(t_data *data, bool first);
static void	shift_camera(t_data *data, int pass);

// les methodes a plusieurs passes redessinent la scene, decalee de moins d'un pixel
void	render_scene(t_data *data)
{
	const unsigned long	start = get_real_time_us();
	const int			passes = aa_passes(data);
	unsigned long		pass_time;
	int					i;

	draw_pass(data, 0);
	pass_time = get_real_time_us() - start;
	data->aa.stats.frame_time_us = 0;
	if (passes < 2)
		return ;
	copy_to_tmp(data);
	add_pass(data, true);
	i = 0;
	while (++i < passes
		&& get_real_time_us() - start < AA_BUDGET_US + pass_time)
	{
		draw_pass(data, i);
		add_pass(data, false);
	}
	resolve_passes(data, i);
	data->aa.stats.frame_time_us = get_real_time_us() - start - pass_time;
}

static void	draw_pass(t_data *data, int pass)
{
	const double	dir_x = data->player.dir_x;
	const double	dir_y = data->player.dir_y;

	shift_camera(data, pass);
	draw_floor_and_ceiling(data);
	render_walls_mt(data);
	if (pass == 0)
		enemy_ai_update_all(data);
	draw_all_entities(data);
	data->player.dir_x = dir_x;
	data->player.dir_y = dir_y;
	data->aa.jitter_y = 0;
}

static void	shift_camera(t_data *data, int pass)
{
	const float	*offset = aa_offset(data, pass);

	data->aa.jitter_y = 0;
	if (!offset)
		return ;
	data->aa.jitter_x = offset[0];
	data->aa.jitter_y = offset[1];
	data->player.dir_x += data->player.plane_x * 2 * offset[0] / WIN_WIDTH;
	data->player.dir_y += data->player.plane_y * 2 * offset[0] / WIN_WIDTH;
}

// 10 bits par couleur : la somme de 4 passes tient dans un entier
static void	add_pass(t_data *data, bool first)
{
	const int			size = data->img.width * data->img.height;
	const unsigned int	*color = (unsigned int *)data->img.addr;
	unsigned int		*sum;
	int					i;

	if (!data->aa.sum)
		data->aa.sum = malloc(sizeof(unsigned int) * size);
	sum = data->aa.sum;
	if (sum && first)
		ft_memset(sum, 0, sizeof(unsigned int) * size);
	i = -1;
	while (sum && ++i < size)
		sum[i] += (color[i] >> 16 & 0xFF) << 20 | (color[i] >> 8 & 0xFF) << 10
			| (color[i] & 0xFF);
}
