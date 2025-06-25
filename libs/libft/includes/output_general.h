/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output_general.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 20:38:39 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/24 11:24:57 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OUTPUT_GENERAL_H
# define OUTPUT_GENERAL_H

# include <stdarg.h>
# include "t_spec.h"

int	output_conversions(int fd, t_spec *spec, va_list args);

#endif