/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/21 13:09:29 by baschnit          #+#    #+#             */
/*   Updated: 2024/09/21 13:09:29 by baschnit         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "libft.h"

void	ft_lstadd_front(t_list **begin_list, t_list *new)
{
	if (*begin_list != NULL)
		ft_lstlast(new)->next = *begin_list;
	*begin_list = new;
}
