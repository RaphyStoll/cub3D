/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:28:15 by blucken           #+#    #+#             */
/*   Updated: 2025/09/02 17:29:01 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLATFORM_H
# define PLATFORM_H

# ifdef __APPLE__
#  define OS_MAC 1
#  define OS_LINUX 0
#  undef mlx_destroy_display
# else
#  define OS_MAC 0
#  define OS_LINUX 1
# endif
# if __APPLE__

void	mlx_destroy_display(t_data *data);
# endif
#endif
