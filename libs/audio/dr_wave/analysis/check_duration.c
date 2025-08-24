/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_duration.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:42 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/24 11:53:09 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"

// Helpers locaux pour afficher la durée sans %f
static void print_duration_line(double seconds, const char *note)
{
	size_t whole;
	int frac;

	if (seconds < 0)
		seconds = 0;
	whole = (size_t)seconds;
	frac = (int)((seconds - (double)whole) * 100.0 + 0.5);
	if (frac >= 100)
	{
		whole += 1;
		frac -= 100;
	}
	ft_dprintf(1, "✅ Duration: %uz.", whole);
	if (frac < 10)
		ft_dprintf(1, "0");
	ft_dprintf(1, "%ds", frac);
	if (note && *note)
		ft_dprintf(1, " %s", note);
	ft_dprintf(1, "\n");
}

void check_duration(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues)
{
	if (analysis->duration_seconds <= 5.0)
	{
		print_duration_line(analysis->duration_seconds, "(Perfect for SFX)");
	}
	else if (analysis->duration_seconds <= 30.0)
	{
		print_duration_line(analysis->duration_seconds, "(Good for short loops)");
	}
	else if (analysis->duration_seconds <= 120.0)
	{
		ft_dprintf(1, "⚠️  ");
		print_duration_line(analysis->duration_seconds, "(Long - consider looping)");
		ft_dprintf(1, "   💡 Consider: Split into shorter segments or use streaming\n");
		*has_issues = true;
	}
	else
	{
		ft_dprintf(1, "❌ ");
		print_duration_line(analysis->duration_seconds, "(Too long for memory loading)");
		ft_dprintf(1, "   💡 Recommend: Use streaming or split into segments\n");
		*is_optimal = false;
		*has_issues = true;
	}
}