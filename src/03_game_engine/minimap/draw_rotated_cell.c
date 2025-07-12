#include "../includes/cub3d.h"
#include "../includes/platform.h"
#include <math.h>

static void rotate_point(double x, double y, double angle, double *rx, double *ry)
{
	*rx = x * cos(angle) - (-y) * sin(angle);
	*ry = x * sin(angle) + (-y) * cos(angle);
	*ry = -*ry;
}

static t_rect calculate_rotated_corners(double corners[4][2], int center_x,
		int center_y, double angle, double half_size)
{
	t_rect bbox;
	int i;
	double corner_pos[4][2];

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

static int is_point_inside_rect(double corners[4][2], int px, int py)
{
	int i;
	int j;
	double edge_x;
	double edge_y;
	double to_point_x;
	double to_point_y;
	double cross_product;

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

static void process_cell_pixel(t_data *data, int px, int py, t_cell_params params,
		double corners[4][2])
{
	double dist_center;
	int center_x;
	int center_y;

	center_x = MINIMAP_SIZE / 2;
	center_y = MINIMAP_SIZE / 2;
	dist_center = sqrt(pow(px - center_x, 2) + pow(py - center_y, 2));
	if (dist_center > params.radius)
		return ;
	if (is_point_inside_rect(corners, px, py) && (params.color & 0xFF000000))
		my_mlx_pixel_put(&data->minimap_img, px, py, params.color);
}

static void fill_rotated_cell(t_data *data, t_rect bbox, double corners[4][2], \
		t_cell_params params)
{
	int px;
	int py;
	int minimap_size;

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

void draw_rotated_cell(t_data *data, int map_x, int map_y, int color,
		int view_radius)
{
	t_cell_params params;
	int cell_size;
	int center_x;
	int center_y;
	double angle;
	double rx;
	double ry;
	double rotated_corners[4][2];
	double enlarged_cell_size;
	int screen_center_x;
	int screen_center_y;
	t_rect bbox;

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
