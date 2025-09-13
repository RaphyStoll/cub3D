/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_over.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:52:03 by blucken           #+#    #+#             */
/*   Updated: 2025/09/13 15:47:24 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	print_game_over(t_data *data)
{
	data->state = DEAD;
	state_machine(data);
	//if (data->keys.enter)
	//	print_xpm(data, "assets/hospital/youaredead.xpm");
	//else
	//	print_xpm(data, "assets/hospital/youdiegpt.xpm");
}
