/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_point.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:54:32 by blucken           #+#    #+#             */
/*   Updated: 2025/09/01 16:55:19 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate_point(t_rot_pt r)
{
	*r.rx = r.x * cos(r.angle) - (-r.y) * sin(r.angle);
	*r.ry = r.x * sin(r.angle) + (-r.y) * cos(r.angle);
	*r.ry = -*r.ry;
}
