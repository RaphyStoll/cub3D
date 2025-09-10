/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_xpm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:52:54 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 16:53:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	print_xpm(t_data *data, char *xpm_path)
{
	t_img   src;
	int     x;
	int     y;
	int     sx;
	int     sy;
	char    *px;
	int     color;
	int     bpp;
	int     ll;
	int     endian;

	if (!data || !data->mlx || !data->win || !xpm_path)
		return ;
	src.img = mlx_xpm_file_to_image(data->mlx, xpm_path,
			&src.width, &src.height);
	if (!src.img)
		return ;
	src.addr = mlx_get_data_addr(src.img, &src.bits_per_pixel,
			&src.line_length, &src.endian);
	if (!src.addr)
	{
		mlx_destroy_image(data->mlx, src.img);
		return ;
	}
	bpp = src.bits_per_pixel / 8;
	ll = src.line_length;
	endian = src.endian;
	(void)endian;
	y = 0;
	while (y < WIN_HEIGHT)
	{
		sy = (src.height * y) / WIN_HEIGHT;
		x = 0;
		while (x < WIN_WIDTH)
		{
			sx = (src.width * x) / WIN_WIDTH;
			px = src.addr + (sy * ll + sx * bpp);
			color = *(unsigned int *)px;
			put_pixel(&data->img, x, y, color);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
	mlx_destroy_image(data->mlx, src.img);
}
