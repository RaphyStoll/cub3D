/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:16:51 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 18:16:51 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_MOVE_H
# define PLAYER_MOVE_H

# include "../../includes/types.h"

typedef struct s_movectx
{
	t_player	*player;
	char		**grid;
	double		speed;
}				t_movectx;

t_movectx		*init_movectx(void);
void			move_forward(t_movectx *ctx);
void			move_backward(t_movectx *ctx);
void			move_left(t_movectx *ctx);
void			move_right(t_movectx *ctx);
void			rotate_player(t_movectx *ctx, double angle);

#endif