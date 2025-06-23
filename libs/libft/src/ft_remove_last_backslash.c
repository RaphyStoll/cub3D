/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_remove_last_backslash.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 00:44:49 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:11:19 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char	*ft_remove_last_backslash(char *line)
{
	char	*i;

	i = line;
	while (*i)
		i++;
	if (i == line)
		return (line);
	i--;
	if (*i == '\\')
		*i = '\0';
	return (line);
}
