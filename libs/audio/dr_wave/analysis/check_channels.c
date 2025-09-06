/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_channels.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:39 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/06 17:41:31 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"

#define CHANNELS "❌ Channels: %u (Too complex for most games)\n"
#define RECOMMEND "   💡 Recommend: Convert to Mono (SFX) or Stereo (music)\n"

void	checks_channels(const t_wav_analysis *analysis, bool *is_optimal,
		bool *has_issues)
{
	if (analysis->channels == 1)
	{
		print_debug("✅ Channels: Mono (Perfect for SFX)\n");
	}
	else if (analysis->channels == 2)
	{
		print_debug("✅ Channels: Stereo (Good for music/ambiance)\n");
	}
	else
	{
		printf_debug(CHANNELS, analysis->channels);
		print_debug(RECOMMEND);
		*is_optimal = false;
		*has_issues = true;
	}
}
