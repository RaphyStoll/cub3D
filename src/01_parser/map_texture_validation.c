/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_texture_validation.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 19:16:01 by blucken           #+#    #+#             */
/*   Updated: 2025/06/26 19:31:58 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	trim_texture_path_for_validation(char **path, int *len);

int	validate_texture_extension(char *texture_path)
{
	int	len;

	if (!texture_path)
		return (0);
	trim_texture_path_for_validation(&texture_path, &len);
	if (len < 4)
		return (0);
	if (ft_strncmp(texture_path + len - 4, ".xpm", 4) != 0)
		return (0);
	return (1);
}

static void	trim_texture_path_for_validation(char **path, int *len)
{
	while (**path && (**path == ' ' || **path == '\t'))
		(*path)++;
	*len = ft_strlen(*path);
	while (*len > 0 && ((*path)[*len - 1] == ' ' || 
		(*path)[*len - 1] == '\t' || (*path)[*len - 1] == '\n'))
		(*len)--;
}
