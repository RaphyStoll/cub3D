/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 20:37:54 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 20:38:15 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	camera_up(t_data *data, int n)
{
	size_t	line_len;
	size_t	total_lines;
	char	*addr;

	if (!data || !data->img.img || !data->img.addr || data->img.line_length <= 0
		|| data->img.height <= 0)
		return ;
	if (n <= 0)
		return ;
	if (n >= data->img.height)
	{
		ft_memset(data->img.addr, 0, (size_t)data->img.height
			* (size_t)data->img.line_length);
		return ;
	}
	addr = (char *)data->img.addr;
	line_len = (size_t)data->img.line_length;
	total_lines = (size_t)data->img.height;
	ft_memmove(addr, addr + (size_t)n * line_len,
		(total_lines - (size_t)n) * line_len);
	ft_memset(addr + (total_lines - (size_t)n)
		* line_len, 0, (size_t)n * line_len);
}

void	camera_down(t_data *data, int n)
{
	if (!data || !data->img.img || n < 0)
		return ;
	(void)n;
}
