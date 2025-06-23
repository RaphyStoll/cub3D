/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_only_spaces.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 02:40:21 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:11:13 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/**
 * @brief test if string is empty or has only spaces
 *
 * @param test str to analyse
 * @return int 1 if only spaces or empty, 0 if other characters
*/
int	ft_str_only_spaces(const char *test)
{
	while (ft_isspace(*test))
		test++;
	if (*test)
		return (0);
	else
		return (1);
}
