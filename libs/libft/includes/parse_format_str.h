/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_format_str.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 11:10:03 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/24 11:23:51 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_FORMAT_STR_H
# define PARSE_FORMAT_STR_H

# include "t_spec.h"

t_spec	*newspec(char *s, char conv);
void	parse_spec(void *spec);
int	get_specs_str_from_format_str(const char *format, t_spec_list **specs);

#endif