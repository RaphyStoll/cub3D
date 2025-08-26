/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_movectx.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:16:13 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 18:18:53 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player_move.h"
#include <stdio.h>
#include <stdlib.h>

t_movectx	*init_movectx(void)
{
	t_movectx	*move;

	move = malloc(sizeof(t_movectx));
	if (!move)
		return (NULL);
	move->grid = NULL;
	move->player = NULL;
	move->speed = 0.0;
	return (move);
}
