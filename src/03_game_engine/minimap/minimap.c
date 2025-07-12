/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blucken <blucken@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 19:03:54 by blucken           #+#    #+#             */
/*   Updated: 2025/07/12 19:03:54 by blucken          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"
#include "../includes/platform.h"
#include <math.h>

/**
 * @brief Rotates a point around the origin (player position)
 *
 * Applies a rotation transformation to the given coordinates using the
 * standard rotation matrix formula:
 * x' = x * cos(angle) - y * sin(angle)
 * y' = x * sin(angle) + y * cos(angle)
 *
 * @param x X coordinate to rotate
 * @param y Y coordinate to rotate
 * @param angle Rotation angle in radians
 * @param rx Pointer to store rotated X coordinate
 * @param ry Pointer to store rotated Y coordinate
 */
void	rotate_point(double x, double y, double angle, double *rx, double *ry)
{
	*rx = x * cos(angle) - (-y) * sin(angle);
	*ry = x * sin(angle) + (-y) * cos(angle);
	*ry = -*ry;
}

/**
 * @brief Calculate rotated corners of a cell
 *
 * Calculates the coordinates of the four corners of a cell after rotation
 * and determines the bounding box of the rotated cell.
 *
 * @param corners Array to store rotated corner coordinates
 * @param center_x X coordinate of cell center on screen
 * @param center_y Y coordinate of cell center on screen
 * @param angle Rotation angle in radians
 * @param half_size Half of the cell size
 * @return t_rect Bounding box of the rotated cell
 */
t_rect	calculate_rotated_corners(double corners[4][2], int center_x,
		int center_y, double angle, double half_size)
{
	t_rect	bbox;
	int		i;
	double	corner_pos[4][2];

	corner_pos[0][0] = -half_size;
	corner_pos[0][1] = -half_size;
	corner_pos[1][0] = half_size;
	corner_pos[1][1] = -half_size;
	corner_pos[2][0] = half_size;
	corner_pos[2][1] = half_size;
	corner_pos[3][0] = -half_size;
	corner_pos[3][1] = half_size;
	bbox.min_x = MINIMAP_SIZE;
	bbox.min_y = MINIMAP_SIZE;
	bbox.max_x = 0;
	bbox.max_y = 0;
	i = -1;
	while (++i < 4)
	{
		rotate_point(corner_pos[i][0], corner_pos[i][1],
			angle, &corners[i][0], &corners[i][1]);
		corners[i][0] += center_x;
		corners[i][1] += center_y;
		if (corners[i][0] < bbox.min_x)
			bbox.min_x = corners[i][0];
		if (corners[i][1] < bbox.min_y)
			bbox.min_y = corners[i][1];
		if (corners[i][0] > bbox.max_x)
			bbox.max_x = corners[i][0];
		if (corners[i][1] > bbox.max_y)
			bbox.max_y = corners[i][1];
	}
	return (bbox);
}

/**
 * @brief Check if a point is inside a rotated rectangle
 *
 * Uses the cross product method to check if a point is inside a rectangle
 * defined by four corners.
 *
 * @param corners Array containing the coordinates of the four corners
 * @param px X coordinate of the point to check
 * @param py Y coordinate of the point to check
 * @return int 1 if inside, 0 if outside
 */
int	is_point_inside_rect(double corners[4][2], int px, int py)
{
	int		i;
	int		j;
	double	edge_x;
	double	edge_y;
	double	to_point_x;
	double	to_point_y;
	double	cross_product;

	i = -1;
	while (++i < 4)
	{
		j = (i + 1) % 4;
		edge_x = corners[j][0] - corners[i][0];
		edge_y = corners[j][1] - corners[i][1];
		to_point_x = px - corners[i][0];
		to_point_y = py - corners[i][1];
		cross_product = edge_x * to_point_y - edge_y * to_point_x;
		if (cross_product < 0)
			return (0);
	}
	return (1);
}

/**
 * @brief Calculate opacity for a minimap cell pixel
 *
 * Computes the appropriate opacity based on distance from center and
 * distance of the cell from the player.
 *
 * @param dist_center Distance from center of minimap
 * @param radius Radius of minimap
 * @param cell_dist Distance of cell from player
 * @param view_radius Maximum view radius
 * @return double Calculated opacity value (0.0 - 1.0)
 */
double	calculate_pixel_opacity(double dist_center, double radius,
		double cell_dist, int view_radius)
{
	double	edge_fade;
	double	cell_fade;
	double	fade_start;
	double	base_opacity;

	base_opacity = 0.9;
	fade_start = radius * 0.7;
	if (dist_center <= fade_start)
		edge_fade = base_opacity;
	else
		edge_fade = base_opacity * (1.0 - ((dist_center - fade_start)
					/ (radius - fade_start)));
	cell_fade = 1.0 - (cell_dist / (view_radius * 1.0));
	if (cell_fade < 0.4)
		cell_fade = 0.4;
	return (edge_fade * cell_fade);
}

/**
 * @brief Draw a pixel on the minimap if it's inside the rotated cell
 *
 * Checks if the pixel is inside the cell and within minimap radius,
 * then draws it with appropriate opacity.
 *
 * @param data Game data structure
 * @param px X coordinate of pixel
 * @param py Y coordinate of pixel
 * @param params Drawing parameters structure
 * @param corners Corner coordinates of the cell
 */
void	process_cell_pixel(t_data *data, int px, int py, t_cell_params params,
		double corners[4][2])
{
	double	dist_center;
	int		center_x;
	int		center_y;

	center_x = MINIMAP_SIZE / 2;
	center_y = MINIMAP_SIZE / 2;
	dist_center = sqrt(pow(px - center_x, 2) + pow(py - center_y, 2));
	if (dist_center > params.radius)
		return ;
	if (is_point_inside_rect(corners, px, py) && (params.color & 0xFF000000))
		my_mlx_pixel_put(&data->minimap_img, px, py, params.color);
}

/**
 * @brief Draw all pixels within a cell's bounding box
 *
 * Processes each pixel in the bounding box of a rotated cell to determine
 * if it should be drawn.
 *
 * @param data Game data structure
 * @param bbox Bounding box of the rotated cell
 * @param corners Rotated corner coordinates
 * @param params Cell parameters
 */
void	fill_rotated_cell(t_data *data, t_rect bbox, double corners[4][2], \
		t_cell_params params)
{
	int	px;
	int	py;
	int	minimap_size;

	minimap_size = MINIMAP_SIZE;
	if (bbox.min_x < 0)
		bbox.min_x = 0;
	if (bbox.min_y < 0)
		bbox.min_y = 0;
	if (bbox.max_x >= minimap_size)
		bbox.max_x = minimap_size - 1;
	if (bbox.max_y >= minimap_size)
		bbox.max_y = minimap_size - 1;
	px = (int)bbox.min_x - 1;
	while (++px <= (int)bbox.max_x)
	{
		py = (int)bbox.min_y - 1;
		while (++py <= (int)bbox.max_y)
			process_cell_pixel(data, px, py, params, corners);
	}
}

/**
 * @brief Draws a single cell on the rotated minimap with proper rotation
 *
 * Creates a rotated representation of a map cell accounting for player
 * orientation and distance fade effects.
 *
 * @param data Game data structure
 * @param map_x Map X coordinate
 * @param map_y Map Y coordinate
 * @param color Cell color
 * @param view_radius The radius of the view circle
 */
void	draw_rotated_cell(t_data *data, int map_x, int map_y, int color,
		int view_radius)
{
	t_cell_params	params;
	int				cell_size;
	int				center_x;
	int				center_y;
	double			angle;
	double			rx;
	double			ry;
	double			rotated_corners[4][2];
	double			enlarged_cell_size;
	int				screen_center_x;
	int				screen_center_y;
	t_rect			bbox;

	cell_size = MINIMAP_SCALE;
	enlarged_cell_size = cell_size * MINIMAP_TILE_MULTIPLIER;
	center_x = MINIMAP_SIZE / 2;
	center_y = MINIMAP_SIZE / 2;
	params.radius = MINIMAP_SIZE / 2.0;
	angle = atan2(-data->player.dir_x, data->player.dir_y);
	rotate_point(-(map_x - floor(data->player.pos_x)),
		- (map_y - floor(data->player.pos_y)), angle, &rx, &ry);
	screen_center_x = center_x + (rx * cell_size);
	screen_center_y = center_y + (ry * cell_size);
	bbox = calculate_rotated_corners(rotated_corners, screen_center_x,
			screen_center_y, angle, enlarged_cell_size / 2.0);
	params.cell_dist = sqrt(pow(map_x - data->player.pos_x, 2)
			+ pow(map_y - data->player.pos_y, 2));
	params.view_radius = view_radius;
	params.color = color;
	fill_rotated_cell(data, bbox, rotated_corners, params);
}
