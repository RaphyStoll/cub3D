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