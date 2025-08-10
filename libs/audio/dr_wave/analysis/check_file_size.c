/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_file_size.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:44 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/08 13:01:57 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"

void	check_file_size(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues)
{
	if (analysis->file_size_mb <= 1.0f)
	{
		ft_dprintf(1, "✅ File Size: %.2f MB\n", analysis->file_size_mb);
	}
	else if (analysis->file_size_mb <= 5.0f)
	{
		ft_dprintf(1, "⚠️  File Size: %.2f MB\n", analysis->file_size_mb);
		*has_issues = true;
	}
	else if (analysis->file_size_mb <= 10.0f)
	{
		ft_dprintf(1, "❌ File Size: %.2f MB\n", analysis->file_size_mb);
		ft_dprintf(1, "   💡 Recommend: Compress or reduce quality\n");
		*is_optimal = false;
		*has_issues = true;
	}
	else
	{
		ft_dprintf(1, "❌ File Size: %.2f MB\n", analysis->file_size_mb);
		ft_dprintf(1, "   💡 Recommend: Significant compression needed\n");
		*is_optimal = false;
		*has_issues = true;
	}
}
