/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_aa.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2028/08/20 14:12:00 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 14:40:32 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "types.h"
#include <stdlib.h>

void	cleanup_aa(t_data *data)
{
	if (!data || !data->mlx)
		return ;
	if (data->aa.tmp_buf.img)
	{
		mlx_destroy_image(data->mlx, data->aa.tmp_buf.img);
		data->aa.tmp_buf.img = NULL;
		data->aa.tmp_buf.addr = NULL;
	}
	if (data->aa.config.taa.history_buffer.img)
	{
		mlx_destroy_image(data->mlx, data->aa.config.taa.history_buffer.img);
		data->aa.config.taa.history_buffer.img = NULL;
		data->aa.config.taa.history_buffer.addr = NULL;
	}
	if (data->aa.config.msaa.sample_buffer.img)
	{
		mlx_destroy_image(data->mlx, data->aa.config.msaa.sample_buffer.img);
		data->aa.config.msaa.sample_buffer.img = NULL;
		data->aa.config.msaa.sample_buffer.addr = NULL;
	}
}
