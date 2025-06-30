/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alloc_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 00:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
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
		write(2, ERROR_MALLOC, ft_strlen(ERROR_MALLOC));
		exit(EXIT_FAILURE);
	}
}
