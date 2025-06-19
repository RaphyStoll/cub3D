/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:13:36 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:13:36 by blucken          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	const char		*start ;
	unsigned char	a;

	a = (unsigned char) c;
	start = s;
	s = s + ft_strlen(s) + 1;
	while (--s >= start)
		if (a == *s)
			return ((char *) s);
	return (NULL);
}
