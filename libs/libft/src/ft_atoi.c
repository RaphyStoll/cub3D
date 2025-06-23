/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 12:06:48 by blucken           #+#    #+#             */
/*   Updated: 2025/06/19 12:06:48 by blucken          ###   ########.ch       */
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
			return (sign == 1 ? -1 : 0); // Débordement
		n = n * 10 + (*nptr - '0');
		nptr++;
	}
	return ((int)(n * sign));
}
