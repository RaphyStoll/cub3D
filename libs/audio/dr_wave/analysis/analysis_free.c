/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analysis_free.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:34:32 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 18:11:24 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../my_dr_wav.h"
#include <stdlib.h>

/**
 * 
 * @brief Free analysis structure and its allocated memory
 * @param analysis Pointer to analysis structure
 */
void	drwav_free_analysis(t_wav_analysis *analysis)
{
	int	i;

	if (!analysis)
		return ;
	if (analysis->filename)
		free(analysis->filename);
	if (analysis->format_name)
		free(analysis->format_name);
	if (analysis->channel_layout)
		free(analysis->channel_layout);
	if (analysis->quality_rating)
		free(analysis->quality_rating);
	i = 0;
	while (i < analysis->warning_count)
	{
		if (analysis->warnings[i])
			free(analysis->warnings[i]);
		i++;
	}
	free(analysis);
}
