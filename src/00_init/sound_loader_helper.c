/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sound_loader_helper.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 01:20:04 by raphalme          #+#    #+#             */
/*   Updated: 2025/09/12 01:20:10 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @brief fonction utilitaire pour charger les sons
 * 
 * sert de helper a la sound_loader en construisant le path complet,
 * le chargeant ainsi que set l'id
 * 
 * @param data structure globale
 * @param rel chemin relatif du son ex:/player/footsteep.wav
 * @param out_id id generer par audio_load_sound
 * @param err_msg message d'erreur ou msg generique si pas de message
 * @return true si le chargement a reussi
 * @return false si le chargement a echoue
 */
bool	load_sound_rel(t_data *data, const char *rel,
				int *out_id, const char *err_msg)
{
	char	*path;
	int		id;

	if (!data || !rel || !out_id)
		return (false);
	if (!err_msg)
		err_msg = "Failed to load sound";
	path = ft_strjoin(data->sounds.path, rel);
	if (!path)
		return (false);
	id = audio_load_sound(&data->audio_system, path);
	free(path);
	if (id < 0)
		return (printf_debug(err_msg), false);
	*out_id = id;
	return (true);
}
