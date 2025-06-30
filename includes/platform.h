/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:35:23 by blucken           #+#    #+#             */
/*   Updated: 2025/06/30 19:34:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLATFORM_H
# define PLATFORM_H

# ifdef __APPLE__
#  define OS_MAC 1
#  define OS_LINUX 0
#  define mlx_destroy_display(x) ((void)(x))
# else
#  define OS_MAC 0
#  define OS_LINUX 1
# endif

#endif
