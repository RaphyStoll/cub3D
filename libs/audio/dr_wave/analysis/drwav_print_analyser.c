/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drwav_print_analyser.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:56 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 16:51:53 by raphalme         ###   ########.fr       */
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
	ft_dprintf(1, "\n=== WAV File Analysis: %s ===\n", info.fname);
	ft_dprintf(1, "📊 Basic Properties:\n");
	ft_dprintf(1, "  Format: %s\n", info.fmtname);
	ft_dprintf(1, "  Channels: %u ", (unsigned)analysis->channels);
	ft_dprintf(1, "(%s)\n", info.layout);
	ft_dprintf(1, "  Sample Rate: %u Hz\n", analysis->sample_rate);
	ft_dprintf(1, "  Bit Depth: %u bits\n", analysis->bits_per_sample);
	print_double_line_2dec("Duration", analysis->duration_seconds, "seconds");
	ft_dprintf(1, "\n📈 Technical Details:\n");
	print_double_line_2dec("File Size", analysis->file_size_mb, "MB");
	print_double_line_0dec("Bitrate", analysis->bitrate_kbps, "kbps");
	ft_dprintf(1, "  Total Frames: %llu\n",
		(unsigned long long)analysis->total_frames);
	ft_dprintf(1, "  Data Size: %llu bytes\n",
		(unsigned long long)analysis->data_size_bytes);
	ft_dprintf(1, "\n🎮 Gaming Assessment:\n");
	ft_dprintf(1, "  Quality Rating: %s\n", info.qrating);
	print_next(analysis);
}

static void	print_next(const t_wav_analysis *analysis)
{
	int			i;
	const char	*w;

	if (analysis->is_game_optimized)
		ft_dprintf(1, "  Game Optimized: ✅ Yes\n");
	else
		ft_dprintf(1, "  Game Optimized: ❌ No\n");
	if (analysis->needs_conversion)
		ft_dprintf(1, "  Needs Conversion: ⚠️ Yes\n");
	else
		ft_dprintf(1, "  Needs Conversion: ✅ No\n");
	if (analysis->warning_count > 0)
	{
		ft_dprintf(1, "\n⚠️ Warnings:\n");
		i = -1;
		while (i++, i < analysis->warning_count)
		{
			if (analysis->warnings[i])
				w = analysis->warnings[i];
			else
				w = "(null)";
			ft_dprintf(1, "  • %s\n", w);
		}
	}
	ft_dprintf(1, "\n");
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
