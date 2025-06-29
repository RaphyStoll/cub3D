/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:44:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/06/29 13:15:15 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WINDOW_H
# define WINDOW_H

# define TITLE_SIZE 32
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