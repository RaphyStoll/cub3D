/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tmp.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 00:39:38 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 00:39:56 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TMP_H
# define TMP_H
# include "../dr_wave/my_dr_wav.h"

typedef struct e_tmp
{
	void	*audio_data;
	ALenum	format;
	ALsizei	frequency;
	ALsizei	size;
}	t_tmp;

#endif