/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:44:24 by raphalme          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/06/30 15:44:20 by raphaelferr      ###   ########.fr       */
=======
/*   Updated: 2025/06/30 16:11:25 by raphaelferr      ###   ########.fr       */
>>>>>>> main
/*                                                                            */
/* ************************************************************************** */

#ifndef WINDOW_H
# define WINDOW_H

# define WIN_HEIGHT 200
# define WIN_WIDTH 200
# define TITLE_SIZE 32

#if defined(__APPLE__)
# include "../../minilibx_opengl/mlx.h"

# define mlx_get_screen_size(x) ((void)x)

#elif defined(__linux__)
# include "../../minilibx-linux/mlx.h"
#else
# error "Unsupported platform: Only macOS and Linux are supported"
#endif
<<<<<<< HEAD
=======

>>>>>>> main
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