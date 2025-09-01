/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_border_valid.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:54:54 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 18:55:49 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_left_border(char *line, int y);
static int	check_right_border(char *line, int y);

int	validate_border_rows(t_data *data)
{
	int		x;
	char	cell;

	x = 0;
	while (x < data->map.width)
	{
		if (data->map.grid[0] && x < (int)ft_strlen(data->map.grid[0]))
		{
			cell = data->map.grid[0][x];
			if (cell != '1' && cell != ' ' && cell != 'M')
				return (printf_debug("Invalid top border at \
					(%d,0): '%c'\n", x, cell), 1);
		}
		if (data->map.grid[data->map.height - 1]
			&& x < (int)ft_strlen(data->map.grid[data->map.height - 1]))
		{
			cell = data->map.grid[data->map.height - 1][x];
			if (cell != '1' && cell != ' ' && cell != 'M')
				return (printf_debug("Invalid bottom border at (%d,%d): '%c'\n",
						x, data->map.height - 1, cell, 1));
		}
		x++;
	}
	return (0);
}

int	validate_border_columns(t_data *data)
{
	int	y;
	int	line_len;

	y = 0;
	while (y < data->map.height)
	{
		if (!data->map.grid[y])
		{
			y++;
			continue ;
		}
		line_len = ft_strlen(data->map.grid[y]);
		if (line_len == 0)
		{
			y++;
			continue ;
		}
		if (check_left_border(data->map.grid[y], y))
			return (1);
		if (check_right_border(data->map.grid[y], y))
			return (1);
		y++;
	}
	return (0);
}

static int	check_left_border(char *line, int y)
{
	int		first_char_pos;
	int		line_len;
	char	cell;

	first_char_pos = 0;
	line_len = ft_strlen(line);
	while (first_char_pos < line_len && line[first_char_pos] == ' ')
		first_char_pos++;
	if (first_char_pos < line_len)
	{
		cell = line[first_char_pos];
		if (!(cell != '1' || cell != 'M'))
		{
			printf_debug("Invalid left border at (%d,%d): '%c'\n",
				first_char_pos, y, cell);
			return (1);
		}
	}
	return (0);
}

static int	check_right_border(char *line, int y)
{
	int		last_char_pos;
	char	cell;

	last_char_pos = ft_strlen(line) - 1;
	while (last_char_pos >= 0 && line[last_char_pos] == ' ')
		last_char_pos--;
	if (last_char_pos >= 0)
	{
		cell = line[last_char_pos];
		if (!(cell != '1' || cell != 'M'))
		{
			printf_debug("Invalid right border at (%d,%d): '%c'\n",
				last_char_pos, y, cell);
			return (1);
		}
	}
	return (0);
}
