/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_double_line_0dec.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 16:06:08 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:39:34 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "my_dr_wav.h"

void	print_double_line_0dec(const char *label, double value,
	const char *unit)
{
	int	rounded;

	if (value < 0)
		value = 0;
	rounded = (int)(value + 0.5);
	if (unit && *unit)
		printf_debug("  %s: %d %s\n", label, rounded, unit);
	else
		printf_debug("  %s: %d\n", label, rounded);
}
