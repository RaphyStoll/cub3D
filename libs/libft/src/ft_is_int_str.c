/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_int_str.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 20:55:00 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:09:56 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_is_int_str(char *s)
{
	int	i;

	i = 0;
	if (!*s)
		return (0);
	while (*s)
	{
		if (i == 0)
		{
			if (*s != '-' && !ft_isdigit(*s))
				return (0);
		}
		else if (!ft_isdigit(*s))
		{
			return (0);
		}
		s++;
		i++;
	}
	return (1);
}
