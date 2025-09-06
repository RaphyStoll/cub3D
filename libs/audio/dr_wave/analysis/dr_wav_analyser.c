/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dr_wav_analyser.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:46 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:43:27 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"
#include "../audio.h"
#include "../../../includes/utils.h"
#include <string.h>

static void	print(int optimized_count, int count, int total_size);
void		drwav_print_summary(const t_wav_analysis *analysis);

// Helpers locaux
static void	print_percent_1dec(int part, int total)
{
	int		whole;
	int		frac;
	double	p;

	if (total <= 0)
		total = 1;
	p = (double)part / (double)total * 100.0;
	whole = (int)p;
	frac = (int)((p - (double)whole) * 10.0 + 0.5);
	if (frac >= 10)
	{
		whole += 1;
		frac -= 10;
	}
	printf_debug("%d.", whole);
	printf_debug("%d", frac);
}

static void	print_double_2dec(double v)
{
	int	whole;
	int	frac;

	whole = (int)v;
	frac = (int)((v - (double)whole) * 100.0 + 0.5);
	if (frac >= 100)
	{
		whole += 1;
		frac -= 100;
	}
	printf_debug("%d.", whole);
	if (frac < 10)
		print_debug("0");
	printf_debug("%d", frac);
}

/**
 * @brief Analyze multiple WAV files and generate report
 * @param filepaths Array of file paths
 * @param count Number of files
 * @return true if all files analyzed successfully
 */
bool	drwav_analyze_collection(char **filepaths, int count)
{
	t_wav_analysis	*analysis;
	int				i;
	int				optimized_count;
	double			total_size;

	if (!filepaths || count <= 0)
		return (false);
	optimized_count = 0;
	total_size = 0.0;
	i = 0;
	while (i < count)
	{
		analysis = drwav_analyze_file(filepaths[i]);
		if (analysis)
		{
			drwav_print_summary(analysis);
			if (analysis->is_game_optimized)
				optimized_count++;
			total_size += analysis->file_size_mb;
			drwav_free_analysis(analysis);
		}
		i++;
	}
	print(optimized_count, count, total_size);
	return (true);
}

static void	print(int optimized_count, int count, int total_size)
{
	int	divisor;

	printf_debug("\n📊 Collection Summary:\n");
	printf_debug("  Total Files: %d\n", count);
	printf_debug("  Game Optimized: %d/%d (", optimized_count, count);
	print_percent_1dec(optimized_count, count);
	printf_debug("%%)\n");
	print_debug("  Total Size: ");
	print_double_2dec((double)total_size);
	printf_debug(" MB\n");
	print_debug("  Average Size: ");
	if (count > 0)
		divisor = count;
	else
		divisor = 1;
	print_double_2dec((double)total_size / (double)divisor);
	print_debug(" MB\n");
}

void	drwav_print_summary(const t_wav_analysis *analysis)
{
	if (!analysis)
		return ;
	print_debug("\n🎵 === Audio Collection Analysis ===\n\n");
	printf_debug("📁 %s | %s | %ux%u@%uHz | ",
		analysis->filename, analysis->format_name, analysis->channels,
		analysis->bits_per_sample, analysis->sample_rate);
	print_double_2dec(analysis->file_size_mb);
	printf_debug("MB | %s\n", analysis->quality_rating);
}
