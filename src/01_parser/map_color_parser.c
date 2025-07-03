/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_color_parser.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 20:15:41 by blucken           #+#    #+#             */
/*   Updated: 2025/07/03 20:16:27 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	cleanup_color_tokens(char **rgb);
static int	validate_color_format(char **rgb);
static int	extract_rgb_values(char **rgb, int *r, int *g, int *b);
static int	validate_color_range(int r, int g, int b);

int	parse_color(char *line)
{
	char	**rgb;
	int		r;
	int		g;
	int		b;
	char	*newline;

	printf_debug("Start parsing line : %s\n", line);
	newline = ft_strchr(line, '\n');
	if (newline)
		*newline = '\0';
	while (*line == ' ' || *line == '\t')
		line++;
	printf_debug("Parsing color line: '%s'\n", line);
	rgb = ft_split(line, ',');
	if (validate_color_format(rgb) == -1)
		return (-1);
	if (extract_rgb_values(rgb, &r, &g, &b) == -1)
		return (-1);
	printf_debug("Color parsed: R:%d G:%d B:%d => 0x%X\n", r, g, b,
		create_rgb(r, g, b));
	return (create_rgb(r, g, b));
}

static void	cleanup_color_tokens(char **rgb)
{
	int	i;

	if (!rgb)
		return ;
	i = 0;
	while (rgb[i])
		safe_free((void **)&rgb[i++]);
	safe_free((void **)&rgb);
}

static int	validate_color_format(char **rgb)
{
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
		return (cleanup_color_tokens(rgb),
			ft_dprintf(STDERR_FILENO, ERROR_COLOR_FMT), -1);
	return (0);
}

static int	extract_rgb_values(char **rgb, int *r, int *g, int *b)
{
	*r = ft_atoi(rgb[0]);
	*g = ft_atoi(rgb[1]);
	*b = ft_atoi(rgb[2]);
	cleanup_color_tokens(rgb);
	if (validate_color_range(*r, *g, *b) == -1)
		return (-1);
	return (0);
}

static int	validate_color_range(int r, int g, int b)
{
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (ft_dprintf(STDERR_FILENO, ERROR_COLOR_VALUE), -1);
	return (0);
}
