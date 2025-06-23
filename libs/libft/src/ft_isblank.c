/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isblank.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 20:52:40 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:10:00 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @brief checks if a character is space or tab
 * 
 * @param c 
 * @return int 
 */
int	ft_isblank(char c)
{
	if (c == ' ' || c == '\t')
		return (1);
	else
		return (0);
}
