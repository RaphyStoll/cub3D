/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_aa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:46:23 by blucken           #+#    #+#             */
/*   Updated: 2025/11/15 15:09:39 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "types.h"
#include <stdlib.h>

static t_config	init_config(void);
static t_stats	init_stats(void);
static t_img	init_buff(t_data *data);

bool	init_aa(t_data *data)
{
	data->aa.config = init_config();
	data->aa.stats = init_stats();
	data->aa.tmp_buf = init_buff(data);
	if (!data->aa.tmp_buf.addr)
		return (false);
	return (true);
}

static t_config	init_config(void)
{
	t_config	config;

	ft_memset(&config, 0, sizeof(t_config));
	config.type = BILINEAR;
	config.enabled = true;
	config.debug_mode = false;
	config.intensity = 1;
	config.f_intensity = AA_INTENSITY_DEFAULT;
	config.fxaa = (t_fxaa){0.063f, 1.0f / 128.0f, 1.0f / 8.0f, 8.0f};
	config.taa = (t_taa){.alpha = 0.15f, .first_frame = true};
	return (config);
}

static	t_stats	init_stats(void)
{
	t_stats	stats;

	ft_memset(&stats, 0, sizeof(t_stats));
	stats.current_algo = BILINEAR;
	return (stats);
}

static	t_img	init_buff(t_data *data)
{
	t_img	tmp_buf;

	tmp_buf.width = data->img.width;
	tmp_buf.height = data->img.height;
	tmp_buf.bits_per_pixel = data->img.bits_per_pixel;
	tmp_buf.line_length = data->img.line_length;
	tmp_buf.endian = data->img.endian;
	tmp_buf.img = mlx_new_image(data->mlx, tmp_buf.width, tmp_buf.height);
	if (!tmp_buf.img)
	{
		tmp_buf.addr = NULL;
		return (tmp_buf);
	}
	tmp_buf.addr = mlx_get_data_addr(tmp_buf.img, &tmp_buf.bits_per_pixel,
			&tmp_buf.line_length, &tmp_buf.endian);
	return (tmp_buf);
}
