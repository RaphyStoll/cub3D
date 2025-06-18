/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cancel_newline_at_end.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 20:59:14 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:09:52 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @brief replaces newline or carriage return + newline at end with \0
 * 
 * @param line string of which newline at the end will be replaced
 */
void	ft_cancel_newline_at_end(char *line)
{
	char	*i;

	i = line;
	while (*i)
		i++;
	if (i == line)
		return ;
	i--;
	if (*i == '\n')
		*i = '\0';
	if (i == line)
		return ;
	i--;
	if (*i == '\r')
		*i = '\0';
}
