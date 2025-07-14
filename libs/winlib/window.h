/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:07:01 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 21:07:51 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WINDOW_H
# define WINDOW_H

# ifndef WIN_WIDTH
#  define WIN_WIDTH 1600
# endif

# ifndef TILE_SIZE
#  define TILE_SIZE 64
# endif

# ifndef WIN_HEIGHT
#  define WIN_HEIGHT 1200
# endif

# if defined(__APPLE__)
#  include "../../minilibx_opengl/mlx.h"
#  define mlx_get_screen_size(x, y, z) ((void)(x), (void)(y), (void)(z), 0)
# else
#  include "../../minilibx-linux/mlx.h"
# endif
typedef struct s_window
{
	void	*mlx_ptr;
	void	*win_ptr;
	int		tile_size;
	int		max_w;
	int		max_h;
}			t_window;

void		win_set_title(t_window *win, char *title);
void		win_put_image(t_window *win, void *img_ptr);
void		win_resize(t_window *win, int w, int h);
void		win_clear(void *mlx_ptr, void *win_ptr);
void		win_destroy(t_window *win);
t_window	*window_init(void);

#endif