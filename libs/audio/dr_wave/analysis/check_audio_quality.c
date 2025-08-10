/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_audio_quality.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:34 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/08 13:02:39 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"

void	check_quality(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues)
{
	ft_dprintf(1, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
	if (analysis->filename)
		ft_dprintf(1, "\n🎮 cub3d Analysis for: %s\n", analysis->filename);
	else
		ft_dprintf(1, "\n🎮 cub3d Optimization Analysis for: Unknown file\n");
	ft_dprintf(1, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
	if (analysis->sample_rate == 44100 || analysis->sample_rate == 48000)
		ft_dprintf(1, "✅ Sample Rate: %u Hz\n", analysis->sample_rate);
	else if (analysis->sample_rate >= 88200)
	{
		ft_dprintf(1, "⚠️  Sample Rate: %u Hz\n", analysis->sample_rate);
		ft_dprintf(1, "   💡 Recommend: Convert to 44100 or 48000 Hz\n");
		*is_optimal = false;
		*has_issues = true;
	}
	else
	{
		ft_dprintf(1, "❌ Sample Rate: %u Hz\n", analysis->sample_rate);
		ft_dprintf(1, "   💡 Recommend: Convert to 44100 or 48000 Hz\n");
		*is_optimal = false;
		*has_issues = true;
	}
}
