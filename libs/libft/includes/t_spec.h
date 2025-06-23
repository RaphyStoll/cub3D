/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   t_spec.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 11:04:39 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:09:42 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef T_SPEC_H
# define T_SPEC_H

typedef struct t_spec
{
	char	*str;
	char	conv;
	char	padding;
	char	sign;
	char	alternate;
	int		width;
	int		precision;
	char	precision_padding;
}	t_spec;

typedef struct s_spec_list
{
	t_spec				*content;
	struct s_spec_list	*next;
}	t_spec_list;

#endif