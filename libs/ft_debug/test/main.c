/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 15:57:17 by blucken           #+#    #+#             */
/*   Updated: 2025/05/13 15:58:51 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_debug.h"

int	main(void)
{
	pid_t	pid;

	printf("Starting debug test...\n");
	if (!init_debug())
		printf("Warning: Debug initialization had some issues, but will continue.\n");
	print_debug("This is a simple debug message");
	printf_debug("This is a formatted debug message: %d\n", 41);
	printf_debug("Testing multiple args: %s %d %.2f\n", "string", 100, 3.14);
	printf("Debug test complete. Check %s for output.\n", DEBUG_FILE);
	pid = fork();

	if (!pid)
	{
		for (int i = 0; i <10 ; i++)
		{
			usleep(50);
			print_debug("child\n");
		}
		exit(0);
	}
	else
	{
		for (int i = 0; i<10; i++)
		{
			usleep(50);
			print_debug("parent\n");
		}
	}
	close_debug_fd();
	return (0);
}
