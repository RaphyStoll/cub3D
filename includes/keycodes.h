/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keycodes.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphaelferreira <raphaelferreira@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:35:11 by blucken           #+#    #+#             */
/*   Updated: 2025/07/15 00:45:06 by raphaelferr      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEYCODES_H
# define KEYCODES_H

# include "platform.h"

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
#  define KEY_V          9
#  define KEY_7          26
#  define KEY_8          28
#  define KEY_9          25
#  define KEY_0          29
#  define KEY_P          35
#  define KEY_L          37
#  define KEY_O          31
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
#  define KEY_V          118
#  define KEY_7          55
#  define KEY_8          56
#  define KEY_9          57
#  define KEY_0          48
#  define KEY_P          112
#  define KEY_L          108
#  define KEY_O          111
# endif

#endif
