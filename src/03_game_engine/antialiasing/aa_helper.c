/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aa_helper.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 02:18:51 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 02:21:23 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_pixel_color(t_data *data, int x, int y)
{
	char	*pixel_addr;
	int		pix_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return (0x000000);
	pix_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pix_index;
	return (*(int *)pixel_addr);
}

void	set_pixel_color(t_data *data, int x, int y, int color)
{
	char	*pixel_addr;
	int		pix_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return ;
	pix_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pix_index;
	*(int *)pixel_addr = color;
	(void)color;
}
