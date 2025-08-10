/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_checker.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:48 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/08 13:03:41 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"
#include "../audio.h"
#include "../../../includes/utils.h"
#include <string.h>

static void	resume(bool *is_optimal, bool *has_issues);

/**
 * @brief Check if WAV file is optimized for gaming with detailed feedback
 * @param analysis Pointer to analysis structure
 * @return true if optimized, false otherwise
 * 
 * This function checks multiple optimization criteria and provides
 * detailed feedback about what needs to be improved.
 */
bool	drwav_is_game_ready(const t_wav_analysis *analysis)
{
	bool	is_optimal;
	bool	has_issues;

	if (!analysis)
	{
		ft_dprintf(2, "❌ Cannot analyze NULL file\n");
		return (false);
	}
	is_optimal = true;
	has_issues = false;
	check_quality(analysis, &is_optimal, &has_issues);
	check_bit_depth(analysis, &is_optimal, &has_issues);
	checks_channels(analysis, &is_optimal, &has_issues);
	check_duration(analysis, &is_optimal, &has_issues);
	check_file_size(analysis, &is_optimal, &has_issues);
	resume(&is_optimal, &has_issues);
	return (is_optimal);
}

static void	resume(bool *is_optimal, bool *has_issues)
{
	ft_dprintf(1, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
	if (is_optimal && !has_issues)
	{
		ft_dprintf(1, "🎉 VERDICT: PERFECTLY OPTIMIZED FOR GAMING! 🎮\n");
	}
	else if (!is_optimal)
	{
		ft_dprintf(1, "❌VERDICT: NEEDS OPTIMIZATION(Critical issues found)\n");
	}
	else if (has_issues)
	{
		ft_dprintf(1, "⚠️  VERDICT: GOOD BUT COULD BE IMPROVED\n");
	}
	ft_dprintf(1, "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
}
