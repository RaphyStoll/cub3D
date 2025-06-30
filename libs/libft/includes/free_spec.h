/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_spec.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 02:34:11 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/24 11:23:46 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FREE_SPEC_H
# define FREE_SPEC_H

# include "t_spec.h"

void	free_spec(void *vspec);
void	free_specs(t_spec_list **specs);

#endif