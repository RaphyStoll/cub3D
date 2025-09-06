/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_file_size.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:44 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:42:26 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"

void	check_file_size(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues)
{
	if (analysis->file_size_mb <= 1.0f)
	{
		printf_debug("✅ File Size: %.2f MB\n", analysis->file_size_mb);
	}
	else if (analysis->file_size_mb <= 5.0f)
	{
		printf_debug("⚠️  File Size: %.2f MB\n", analysis->file_size_mb);
		*has_issues = true;
	}
	else if (analysis->file_size_mb <= 10.0f)
	{
		printf_debug("❌ File Size: %.2f MB\n", analysis->file_size_mb);
		print_debug("   💡 Recommend: Compress or reduce quality\n");
		*is_optimal = false;
		*has_issues = true;
	}
	else
	{
		printf_debug("❌ File Size: %.2f MB\n", analysis->file_size_mb);
		print_debug("   💡 Recommend: Significant compression needed\n");
		*is_optimal = false;
		*has_issues = true;
	}
}
