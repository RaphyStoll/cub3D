/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_point.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:23:50 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 20:23:55 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate_point(double x, double y, double angle, double *rx, double *ry)
{
	*rx = x * cos(angle) - (-y) * sin(angle);
	*ry = x * sin(angle) + (-y) * cos(angle);
	*ry = -*ry;
}
