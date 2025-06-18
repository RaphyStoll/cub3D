/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:35:51 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:35:52 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLATFORM_H
# define PLATFORM_H

# if defined(__APPLE__)
#  define OS_MAC 1
#  define OS_LINUX 0
#  define mlx_destroy_display(x) ((void)x)
# else
#  define OS_MAC 0
#  define OS_LINUX 1
# endif

// Key codes
# if OS_MAC
#  define KEY_ESC        53
#  define KEY_W          13
#  define KEY_A          0
#  define KEY_S          1
#  define KEY_D          2
#  define KEY_LEFT       123
#  define KEY_RIGHT      124
#  define KEY_UP         126
#  define KEY_DOWN       125
#  define KEY_TAB        48
#  define KEY_SPACE      49
#  define KEY_SHIFT      257
#  define KEY_CTRL       256
#  define KEY_M          46
#  define KEY_E          14
# else
#  define KEY_ESC        65307
#  define KEY_W          119
#  define KEY_A          97
#  define KEY_S          115
#  define KEY_D          100
#  define KEY_LEFT       65361
#  define KEY_RIGHT      65363
#  define KEY_UP         65362
#  define KEY_DOWN       65364
#  define KEY_TAB        65289
#  define KEY_SPACE      32
#  define KEY_SHIFT      65505
#  define KEY_CTRL       65507
#  define KEY_M          109
#  define KEY_E          101
# endif

#endif
