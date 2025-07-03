/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 10:58:20 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 10:59:39 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WINDOW_H
# define WINDOW_H

# define WIN_HEIGHT 200
# define WIN_WIDTH 200
# define TITLE_SIZE 32

# if defined(__APPLE__)
#  include "../../minilibx_opengl/mlx.h"
#  define mlx_get_screen_size(x, y, z) ((void)(x), (void)(y), (void)(z), 1)

# elif defined(__linux__)
#  include "../../minilibx-linux/mlx.h"
# else
#  error "Unsupported platform: Only macOS and Linux are supported"
# endif

typedef struct s_window
{
	void	*mlx_ptr;
	void	*win_ptr;
	int		title_size;
	int		max_w;
	int		max_h;

}			t_window;

void		win_set_title(t_window *win, char *title);
void		win_put_image(t_window *win, void *img_ptr);
void		win_resize(t_window *win, int w, int h);
void		win_clear(t_window *win);
void		win_destroy(t_window *win);
t_window	*window_init(void);

#endif