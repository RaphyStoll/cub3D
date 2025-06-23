/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 14:12:09 by blucken           #+#    #+#             */
/*   Updated: 2025/06/18 14:12:09 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

void	s_next(t_list *mapped, t_list **previous, t_list **start, t_list **lst)
{
	mapped->next = (NULL);
	if (*previous)
		(*previous)->next = mapped;
	*previous = mapped;
	*lst = (*lst)->next;
	if (!*start)
		*start = mapped;
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*mapped;
	t_list	*previous;
	t_list	*start;
	void	*content;

	start = (NULL);
	previous = (NULL);
	while (lst)
	{
		content = f(lst->content);
		if (!content)
		{
			ft_lstclear(&start, del);
			return (NULL);
		}
		mapped = ft_lstnew(content);
		if (!mapped)
		{
			del(content);
			ft_lstclear(&start, del);
			return (NULL);
		}
		s_next(mapped, &previous, &start, &lst);
	}
	return (start);
}
