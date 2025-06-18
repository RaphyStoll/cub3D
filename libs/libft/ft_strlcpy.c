/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:10:15 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:10:15 by blucken          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	index;

	index = 0;
	while (*src)
	{
		if (index + 1 < size)
		{
			*dst = *src;
			dst++;
		}
		src++;
		index++;
	}
	if (size != 0)
		*dst = '\0';
	return (index);
}
