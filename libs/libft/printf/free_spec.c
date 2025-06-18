/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_spec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:09:16 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:09:17 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "t_spec.h"
#include "libft.h"

void	free_spec(void *vspec)
{
	t_spec	*spec;

	spec = (t_spec *) vspec;
	free(spec->str);
	free(spec);
}

void	free_specs(t_spec_list **specs)
{
	ft_lstclear((t_list **) specs, &free_spec);
}
