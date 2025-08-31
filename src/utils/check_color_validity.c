/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_color_validity.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:17:00 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:17:05 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_color_validity(t_data *data)
{
	if (!data)
		return (0);
	if (data->debug_mode)
	{
		printf_debug("Floor color: %d\n", data->floor_color);
		printf_debug("Ceiling color: %d\n", data->ceiling_color);
	}
	if (data->floor_color == -1 || data->ceiling_color == -1)
		return (0);
	return (1);
}
