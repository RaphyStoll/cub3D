/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_memory.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:14:53 by blucken           #+#    #+#             */
/*   Updated: 2025/08/14 17:55:15 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Safe malloc with error handling and cleanup
 * @param size Size to allocate
 * @param data Game data for cleanup on failure
 * @return Allocated memory pointer
 */
void	*safe_malloc(size_t size, t_data *data)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
	{
		if (data)
			cleanup(data);
		(void)write(2, ERROR_MALLOC, ft_strlen(ERROR_MALLOC));
		exit(EXIT_FAILURE);
	}
	return (ptr);
}
