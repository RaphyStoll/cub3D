/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_double_line_2dec.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 16:06:22 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:39:52 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "my_dr_wav.h"

void	print_double_line_2dec(const char *label, double value,
	const char *unit)
{
	int	whole;
	int	frac;

	if (value < 0)
		value = 0;
	whole = (int)value;
	frac = (int)((value - (double)whole) * 100.0 + 0.5);
	if (frac >= 100)
	{
		whole += 1;
		frac -= 100;
	}
	printf_debug("  %s: %d.", label, whole);
	if (frac < 10)
		printf_debug("0");
	printf_debug("%d", frac);
	if (unit && *unit)
		printf_debug(" %s\n", unit);
	else
		printf_debug("\n");
}
