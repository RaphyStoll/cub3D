/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drwav_print_analyser.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:56 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:45:19 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"
#include "../audio.h"
#include "analysis.h"
#include "../../../includes/utils.h"
#include "../../../includes/debug.h"

#include <stdlib.h>
#include <string.h>

static void	print_next(const t_wav_analysis *analysis);
static void	init(t_info *info, const t_wav_analysis *analysis);

/**
 * @brief Print detailed analysis report to stdout
 * @param analysis Pointer to analysis structure
 */
void	drwav_print_analysis(const t_wav_analysis *analysis)
{
	t_info	info;

	init(&info, analysis);
	printf_debug("\n=== WAV File Analysis: %s ===\n", info.fname);
	print_debug("📊 Basic Properties:\n");
	printf_debug("  Format: %s\n", info.fmtname);
	printf_debug("  Channels: %u ", (unsigned)analysis->channels);
	printf_debug("(%s)\n", info.layout);
	printf_debug("  Sample Rate: %u Hz\n", analysis->sample_rate);
	printf_debug("  Bit Depth: %u bits\n", analysis->bits_per_sample);
	print_double_line_2dec("Duration", analysis->duration_seconds, "seconds");
	print_debug("\n📈 Technical Details:\n");
	print_double_line_2dec("File Size", analysis->file_size_mb, "MB");
	print_double_line_0dec("Bitrate", analysis->bitrate_kbps, "kbps");
	printf_debug("  Total Frames: %llu\n",
		(unsigned long long)analysis->total_frames);
	printf_debug("  Data Size: %llu bytes\n",
		(unsigned long long)analysis->data_size_bytes);
	print_debug("\n🎮 Gaming Assessment:\n");
	printf_debug("  Quality Rating: %s\n", info.qrating);
	print_next(analysis);
}

static void	print_next(const t_wav_analysis *analysis)
{
	int			i;
	const char	*w;

	if (analysis->is_game_optimized)
		print_debug("  Game Optimized: ✅ Yes\n");
	else
		print_debug("  Game Optimized: ❌ No\n");
	if (analysis->needs_conversion)
		print_debug("  Needs Conversion: ⚠️ Yes\n");
	else
		print_debug("  Needs Conversion: ✅ No\n");
	if (analysis->warning_count > 0)
	{
		print_debug("\n⚠️ Warnings:\n");
		i = -1;
		while (i++, i < analysis->warning_count)
		{
			if (analysis->warnings[i])
				w = analysis->warnings[i];
			else
				w = "(null)";
			printf_debug("  • %s\n", w);
		}
	}
	print_debug("\n");
}

static void	init(t_info *info, const t_wav_analysis *analysis)
{
	if (!analysis)
		return ;
	if (analysis->filename)
		info->fname = analysis->filename;
	else
		info->fname = "(unknown)";
	if (analysis->format_name)
		info->fmtname = analysis->format_name;
	else
		info->fmtname = "Unknown";
	if (analysis->channel_layout)
		info->layout = analysis->channel_layout;
	else
		info->layout = "Unknown";
	if (analysis->quality_rating)
		info->qrating = analysis->quality_rating;
	else
		info->qrating = "Unknown";
}
