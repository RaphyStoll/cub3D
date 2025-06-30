/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_texture_parser.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:15:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_if_texture_path(char *str)
{
	int	len;

	if (!str)
		return (0);
	while (*str && (*str == ' ' || *str == '\t'))
		str++;
	len = ft_strlen(str);
	if (len > 4 && str[0] == '.' && str[1] == '/')
		return (1);
	return (0);
}
