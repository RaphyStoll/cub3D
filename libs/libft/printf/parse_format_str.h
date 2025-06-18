/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_format_str.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 11:10:03 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:09:38 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_FORMAT_STR_H
# define PARSE_FORMAT_STR_H

# include "t_spec.h"

t_spec	*newspec(char *s, char conv);
void	parse_spec(void *spec);

#endif