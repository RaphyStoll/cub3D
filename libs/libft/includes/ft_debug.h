/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_debug.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 14:52:48 by blucken           #+#    #+#             */
/*   Updated: 2025/09/06 17:56:52 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_DEBUG_H
# define FT_DEBUG_H

# include <stdio.h>
# include <stdarg.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <stdlib.h>
# include <string.h>
# include <errno.h>
# include <signal.h>
# include <semaphore.h>
# include <stdbool.h>
# include <stddef.h>
# include "ft_snprintf.h"

extern int		g_debug_fd;
extern int		g_debug_mode;
extern sem_t	*g_sem_write;

# ifndef DEBUG_FILE
#  define DEBUG_FILE "debug.log"
# endif
# ifndef DEBUG_MODE
#  define DEBUG_MODE 1
# endif
# ifndef PRINT_PID
#  define PRINT_PID 0
# endif

# ifndef SEM_NAME_WRITE
#  define SEM_NAME_WRITE "/sem_debug_write"
# endif

bool	init_debug(void);
bool	init_semaphore(void);
int		close_debug_fd(void);
void	print_debug(char *msg);
int		printf_debug(const char *format, ...);
int		ft_dprintf(int fd, const char *format, ...);

#endif