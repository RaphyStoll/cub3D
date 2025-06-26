/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 22:41:05 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 22:41:33 by blucken          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <stddef.h>

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	int	sign;
	long	n;

	while (ft_isspace(*nptr))
		nptr++;
	sign = 1;
	if (*nptr == '-' || *nptr == '+')
		sign = 1 + '+' - (*(nptr++));
	n = 0;
	while (ft_isdigit(*nptr))
	{
		if (n > (LONG_MAX - (*nptr - '0')) / 10)
		{
			if (sign == 1)
				return (-1);
			return (0);
		}
		n = n * 10 + (*nptr - '0');
		nptr++;
	}
	return ((int)(n * sign));
}
