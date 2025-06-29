/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 11:44:24 by raphalme          #+#    #+#             */
/*   Updated: 2025/06/28 17:27:12 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WINDOW_H
# define WINDOW_H

# define TITLE_SIZE 32
typedef struct s_window
{
	void	*mlx_ptr;
	int		win_width;
	int		win_height;
	void	*win_ptr;
	int		title_size;
	int		max_w;
	int		max_h;

}			t_window;

#endif