/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output_hex_int_ptr.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/13 20:08:27 by baschnit          #+#    #+#             */
/*   Updated: 2025/06/18 14:09:34 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OUTPUT_HEX_INT_PTR_H
# define OUTPUT_HEX_INT_PTR_H

int	ft_printf_int(int fd, t_spec *spec, int n);
int	ft_printf_pointer(int fd, t_spec *spec, void *ptr);
int	ft_printf_unsigned_int(int fd, t_spec *spec, unsigned int n);

#endif