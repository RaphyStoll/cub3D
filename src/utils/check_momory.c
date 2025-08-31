/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_momory.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:16:15 by blucken           #+#    #+#             */
/*   Updated: 2025/08/31 19:16:54 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	check_memory_linux(t_data *data);
static void	check_memory_mac(t_data *data);

void	check_memory_usage(t_data *data)
{
	static int	count = 0;

	if (!data->debug_mode || ++count % 100)
		return ;
	if (OS_MAC)
		check_memory_mac(data);
	else if (OS_LINUX)
		check_memory_linux(data);
}

static void	check_memory_mac(t_data *data)
{
	if (data->debug_mode)
		system("ps -o rss= -p $PPID | \
			awk '{print \"Memory usage: \"$1\" KB\"}'");
}

static void	check_memory_linux(t_data *data)
{
	FILE			*stat;
	unsigned long	vm_size;

	if (!data->debug_mode)
		return ;
	stat = fopen("/proc/self/stat", "r");
	if (stat)
	{
		(void)fscanf(stat, "%*d %*s %*c %*d %*d %*d %*d %*d %*u %*u \
			%*u %*u %*u %*u %*u %*d %*d %*d %*d %*d %*d %*u %lu", &vm_size);
		fclose(stat);
		ft_printf("Memory usage: %lu KB\n", vm_size / 1024);
		data->debug.memory = vm_size / 1000;
	}
	else
		ft_printf("Error: stat not found\n");
}
