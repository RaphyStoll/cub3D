/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_memory.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 00:00:00 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Safe malloc for arrays with overflow protection
 * @param nmemb Number of elements
 * @param size Size of each element
 * @param data Game data for cleanup on failure
 * @return Allocated and zeroed memory pointer
 */
void	*safe_malloc_array(size_t nmemb, size_t size, t_data *data)
{
	size_t	total_size;

	if (nmemb == 0 || size == 0)
		return (malloc(0));
	if (size > 0 && nmemb > SIZE_MAX / size)
	{
		if (data)
			cleanup(data);
		write(2, "Error: Memory allocation would overflow\n", 39);
		exit(EXIT_FAILURE);
	}
	total_size = nmemb * size;
	return (safe_malloc(total_size, data));
}
