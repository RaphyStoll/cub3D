/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstremove.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:12:04 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:12:04 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "libft.h"

void	ft_lstremove(t_list *to_remove, t_list **list, void (*del)(void*))
{
	t_list	*previous;

	previous = *list;
	if (previous == to_remove)
	{
		*list = previous->next;
		del(to_remove->content);
		free(to_remove);
		return ;
	}
	while (previous && previous->next != to_remove)
		previous = previous->next;
	if (!previous)
		return ;
	previous->next = to_remove->next;
	del(to_remove->content);
	free(to_remove);
}
