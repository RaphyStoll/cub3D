/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_over.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:52:03 by blucken           #+#    #+#             */
/*   Updated: 2025/09/10 16:52:18 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	print_game_over(t_data *data)
{
	if (data->keys.enter)
		print_xpm(data, "assets/hospital/youaredead.xpm");
	else
		print_xpm(data, "assets/hospital/youdiegpt.xpm");
}
