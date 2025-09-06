/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_play_count_stop.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:30:45 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/04 15:04:18 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "audio.h"
#include "AL/al.h"

void	sound_play_count_stop(t_data *d)
{
	if (!d)
		return ;
	d->sounds.looper_active = 0;
}
