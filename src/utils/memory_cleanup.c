/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:39:51 by blucken           #+#    #+#             */
/*   Updated: 2025/07/09 15:39:51 by blucken          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief Safely free a pointer and set it to NULL
 * @param ptr Pointer to the pointer to free
 */
void	safe_free(void **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
}
