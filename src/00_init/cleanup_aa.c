/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_aa.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2028/08/20 14:12:00 by blucken           #+#    #+#             */
/*   Updated: 2025/11/15 15:08:09 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "types.h"
#include <stdlib.h>

void	cleanup_aa(t_data *data)
{
	if (!data || !data->mlx)
		return ;
	safe_free((void **)&data->aa.sum);
	safe_free((void **)&data->aa.config.taa.history);
	if (data->aa.tmp_buf.img)
	{
		mlx_destroy_image(data->mlx, data->aa.tmp_buf.img);
		data->aa.tmp_buf.img = NULL;
		data->aa.tmp_buf.addr = NULL;
	}
}
