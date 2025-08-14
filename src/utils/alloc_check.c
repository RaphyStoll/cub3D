/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alloc_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 00:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/08/14 17:54:37 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Check if allocation was successful, exit with cleanup if not
 * @param ptr Pointer to check
 * @param data Game data for cleanup on failure
 */
void	check_alloc(void *ptr, t_data *data)
{
	if (!ptr)
	{
		if (data)
			cleanup(data);
		(void)write(2, ERROR_MALLOC, ft_strlen(ERROR_MALLOC));
		exit(EXIT_FAILURE);
	}
}
