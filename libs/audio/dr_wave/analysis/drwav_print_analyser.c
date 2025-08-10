/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drwav_print_analyser.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:56 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/08 15:03:44 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"
#include "../audio.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <string.h>

static void	print_next(const t_wav_analysis *analysis);

// Helpers pour imprimer des doubles sans utiliser %f ni %02d
static void	print_double_line_2dec(const char *label, double value, const char *unit)
{
	int whole;
	int frac;

	if (value < 0)
		value = 0; // les valeurs ici sont censées être positives
	whole = (int)value;
	frac = (int)((value - (double)whole) * 100.0 + 0.5);
	if (frac >= 100)
	{
		whole += 1;
		frac -= 100;
	}
	ft_dprintf(1, "  %s: %d.", label, whole);
	if (frac < 10)
		ft_dprintf(1, "0");
	ft_dprintf(1, "%d", frac);
	if (unit && *unit)
		ft_dprintf(1, " %s\n", unit);
	else
		ft_dprintf(1, "\n");
}

static void	print_double_line_0dec(const char *label, double value, const char *unit)
{
	int rounded;

	if (value < 0)
		value = 0;
	rounded = (int)(value + 0.5);
	if (unit && *unit)
		ft_dprintf(1, "  %s: %d %s\n", label, rounded, unit);
	else
		ft_dprintf(1, "  %s: %d\n", label, rounded);
}

/**
 * @brief Print detailed analysis report to stdout
 * @param analysis Pointer to analysis structure
 */
void	drwav_print_analysis(const t_wav_analysis *analysis)
{
	const char	*fname;
	const char	*fmtname;
	const char	*layout;
	const char	*qrating;

	if (!analysis)
		return ;
	if (analysis->filename)
		fname = analysis->filename;
	else
		fname = "(unknown)";
	if (analysis->format_name)
		fmtname = analysis->format_name;
	else
		fmtname = "Unknown";
	if (analysis->channel_layout)
		layout = analysis->channel_layout;
	else
		layout = "Unknown";
	if (analysis->quality_rating)
		qrating = analysis->quality_rating;
	else
		qrating = "Unknown";
	ft_dprintf(1, "\n=== WAV File Analysis: %s ===\n", fname);
	ft_dprintf(1, "📊 Basic Properties:\n");
	ft_dprintf(1, "  Format: %s\n", fmtname);
	// Séparer l'affichage pour éviter les formats mixtes dans un seul appel
	ft_dprintf(1, "  Channels: %u ", (unsigned)analysis->channels);
	ft_dprintf(1, "(%s)\n", layout);
	ft_dprintf(1, "  Sample Rate: %u Hz\n", analysis->sample_rate);
	ft_dprintf(1, "  Bit Depth: %u bits\n", analysis->bits_per_sample);
	// Duration avec 2 décimales, sans %f
	print_double_line_2dec("Duration", analysis->duration_seconds, "seconds");
	ft_dprintf(1, "\n📈 Technical Details:\n");
	// File Size avec 2 décimales, sans %f
	print_double_line_2dec("File Size", analysis->file_size_mb, "MB");
	// Bitrate arrondi à l'entier, sans %f
	print_double_line_0dec("Bitrate", analysis->bitrate_kbps, "kbps");
	ft_dprintf(1, "  Total Frames: %llu\n", (unsigned long long)analysis->total_frames);
	ft_dprintf(1, "  Data Size: %llu bytes\n", (unsigned long long)analysis->data_size_bytes);
	ft_dprintf(1, "\n🎮 Gaming Assessment:\n");
	ft_dprintf(1, "  Quality Rating: %s\n", qrating);
	print_next(analysis);
}

static void	print_next(const t_wav_analysis *analysis)
{
	int		i;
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
		i = 0;
		while (i < analysis->warning_count)
		{
			if (analysis->warnings[i])
				w = analysis->warnings[i];
			else
				w = "(null)";
			ft_dprintf(1, "  • %s\n", w);
			i++;
		}
	}
	ft_dprintf(1, "\n");
}
