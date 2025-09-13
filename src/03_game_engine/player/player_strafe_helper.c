/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_strafe_helper.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 11:16:33 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/13 11:17:43 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Get the effective movement speed based on sprint state.
 *
 * @param data Pointer to the game data structure.
 * @return Effective movement speed (normal or sprinting).
 */
double	get_effective_speed(t_data *data)
{
	if (data->keys.shift)
		return (data->player.movespeed * SPRINT_FACTOR);
	return (data->player.movespeed);
}
