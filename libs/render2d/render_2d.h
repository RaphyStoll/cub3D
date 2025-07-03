/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_2d.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 22:55:39 by raphaelferr       #+#    #+#             */
/*   Updated: 2025/07/03 18:30:13 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_2D_H
# define RENDER_2D_H
# include "../../includes/types.h"

# ifndef TILE_SIZE
#  define TILE_SIZE 32
# endif

# ifndef PLAYER_SPEED
#  define PLAYER_SPEED 0.05
# endif

# ifndef ROT_SPEED
#  define ROT_SPEED 0.05
# endif

# define COLOR_WALL 0x222222
# define COLOR_EMPTY 0xAAAAAA
# define COLOR_PLAYER 0xFF0000
# define COLOR_DIR 0x00FF00

typedef struct s_render2d
{
	void		*mlx;
	void		*win;
	t_player	*player;
	char		**grid;
}				t_render2d;

t_render2d		*init_render(void);
void			draw_square(t_render2d *ctx, int x, int y, int color);
void			draw_map_2d(t_render2d *ctx);
void			draw_player(t_render2d *ctx);
void			draw_direction(t_render2d *ctx);

#endif