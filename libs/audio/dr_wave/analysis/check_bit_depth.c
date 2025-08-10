/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_bit_depth.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:36 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/08 13:01:05 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"

void	check_bit_depth(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues)
{
	if (analysis->bits_per_sample == 16)
		ft_dprintf(1, "✅ Bit Depth: %u-bit\n", analysis->bits_per_sample);
	else if (analysis->bits_per_sample == 24)
	{
		ft_dprintf(1, "⚠️  Bit Depth: %u-bit\n", analysis->bits_per_sample);
		ft_dprintf(1, "   💡 Recommend: Convert to 16-bit for performance\n");
		*has_issues = true;
	}
	else if (analysis->bits_per_sample >= 32)
	{
		ft_dprintf(1, "❌ Bit Depth: %u-bit\n", analysis->bits_per_sample);
		ft_dprintf(1, "   💡 Recommend: Convert to 16-bit\n");
		*is_optimal = false;
		*has_issues = true;
	}
	else
	{
		ft_dprintf(1, "❌ Bit Depth: %u-bit\n", analysis->bits_per_sample);
		ft_dprintf(1, "   💡 Recommend: Use 16-bit\n");
		*is_optimal = false;
		*has_issues = true;
	}
}
