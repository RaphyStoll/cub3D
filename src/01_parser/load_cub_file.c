/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_cub_file.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 18:35:26 by blucken           #+#    #+#             */
/*   Updated: 2025/10/29 16:45:18 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	print_file_debug(t_data *data);

bool	load_cub_file(t_data *data, char *file_path)
{
	t_load_file	l;

	l.fd = open(file_path, O_RDONLY);
	if (l.fd < 0)
		return (ft_dprintf(STDERR_FILENO, ERROR_OPEN), true);
	l.cap = 8;
	l.len = 0;
	if (!set(&data->cub_file, ft_calloc(l.cap + 1, sizeof(char *))))
		return (close(l.fd), ft_dprintf(STDERR_FILENO, ERROR_MALLOC), true);
	while (set(&l.line, get_next_line(l.fd)))
	{
		if (l.len + 1 >= l.cap)
		{
			l.cap *= 2;
			if (!set(&l.new_arr, ft_calloc(l.cap + 1, sizeof(char *))))
				return (close(l.fd), free_2d_array(&data->cub_file),
					ft_dprintf(STDERR_FILENO, ERROR_MALLOC), true);
			ft_memcpy(l.new_arr, data->cub_file, (l.len + 1) * sizeof(char *));
			free(data->cub_file);
			//free(l.line);
			data->cub_file = l.new_arr;
		}
		data->cub_file[l.len++] = l.line;
		data->cub_file[l.len] = NULL;
	}
	return (close(l.fd), print_file_debug(data), false);
}

static void	print_file_debug(t_data *data)
{
	int	index;

	index = 0;
	if (!DEBUG_MODE)
		return ;
	printf_debug("\n+++ .cub file content +++\n");
	while (data->cub_file && data->cub_file[index])
	{
		printf_debug("%s", data->cub_file[index]);
		index++;
	}
	printf_debug("+++ .cub file EOF reach +++\n");
}
