/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   t_arg.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 20:38:12 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:09:41 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef T_ARG_H
# define T_ARG_H

typedef struct t_arg
{
	char			*s;
	char			c;
	int				i;
	unsigned int	u;
	void			*p;
}	t_arg;

#endif