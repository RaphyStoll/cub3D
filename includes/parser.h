/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 09:17:46 by blucken           #+#    #+#             */
/*   Updated: 2025/06/19 09:25:10 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include <stdbool.h>

// Forward declaration of t_data which is defined in test.c
typedef struct s_data t_data;

// Parser function prototype
bool    parser(char *map_path, t_data *data);

#endif