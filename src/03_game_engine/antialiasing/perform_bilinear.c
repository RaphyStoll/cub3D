#include <cub3d.h>
#include <types.h>
#include <stdbool.h>
#include <stdlib.h>

static int	get_pixel_color(t_data *data, int x, int y)
{
	char	*pixel_addr;
	int		pixel_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return (0x000000);
	pixel_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pixel_index;
	return (*(int *)pixel_addr);
}

static void	set_pixel_color(t_data *data, int x, int y, int color)
{
	char	*pixel_addr;
	int		pixel_index;

	if (x < 0 || x >= data->img.width || y < 0 || y >= data->img.height)
		return ;
	pixel_index = y * data->img.line_length + x * (data->img.bits_per_pixel / 8);
	pixel_addr = data->img.addr + pixel_index;
	*(int *)pixel_addr = color;
}

static int	average_colors(int *colors)
{
	int	total_r;
	int	total_g;
	int	total_b;
	int	i;

	total_r = 0;
	total_g = 0;
	total_b = 0;
	i = 0;
	while (i < 4)
	{
		total_r += (colors[i] >> 16) & 0xFF;
		total_g += (colors[i] >> 8) & 0xFF;
		total_b += colors[i] & 0xFF;
		i++;
	}
	return (create_rgb(total_r >> 2, total_g >> 2, total_b >> 2));
}

static int	apply_aa_filter(t_data *data, int x, int y)
{
	int	neighbor_colors[4];

	neighbor_colors[0] = get_pixel_color(data, x, y);           // Centre
	neighbor_colors[1] = get_pixel_color(data, x + 1, y);       // Droite
	neighbor_colors[2] = get_pixel_color(data, x, y + 1);       // Bas
	neighbor_colors[3] = get_pixel_color(data, x + 1, y + 1);   // Diagonal
	
	return (average_colors(neighbor_colors));
}

static bool	is_edge_pixel(t_data *data, int x, int y)
{
	int	center_color;
	int	right_color;
	int	bottom_color;
	int	color_diff_threshold;
	int	diff_r;
	int diff_g;
	int diff_b;

	color_diff_threshold = AA_MERGE_MAX;
	center_color = get_pixel_color(data, x, y);
	right_color = get_pixel_color(data, x + 1, y);
	bottom_color = get_pixel_color(data, x, y + 1);

	diff_r = abs(((center_color >> 16) & 0xFF) - ((right_color >> 16) & 0xFF));
	diff_g = abs(((center_color >> 8) & 0xFF) - ((right_color >> 8) & 0xFF));
	diff_b = abs((center_color & 0xFF) - (right_color & 0xFF));
	if (diff_r > color_diff_threshold || diff_g > color_diff_threshold || diff_b > color_diff_threshold)
		return (true);

	diff_r = abs(((center_color >> 16) & 0xFF) - ((bottom_color >> 16) & 0xFF));
	diff_g = abs(((center_color >> 8) & 0xFF) - ((bottom_color >> 8) & 0xFF));
	diff_b = abs((center_color & 0xFF) - (bottom_color & 0xFF));
	if (diff_r > color_diff_threshold || diff_g > color_diff_threshold || diff_b > color_diff_threshold)
		return (true);
	
	return (false);
}

void perform_bilinear(t_data *data)
{
	int	x;
	int	y;
	int	smoothed_color;
	int	original_color;

	if (!data->aa.config.enabled || data->aa.config.type != BILINEAR)
		return ;
	y = 0;
	while (y < data->img.height - 2)
	{
		x = 0;
		while (x < data->img.width - 2)
		{
			if (is_edge_pixel(data, x, y))
			{
				original_color = get_pixel_color(data, x, y);
				smoothed_color = apply_aa_filter(data, x, y);
				if (DEBUG_AA)
					printf("Pixel (%d,%d) - Original: 0x%06X, Smoothed: 0x%06X\n", 
						x, y, original_color, smoothed_color);
				set_pixel_color(data, x, y, smoothed_color);
			}
			x += data->aa.config.intensity;
		}
		y += data->aa.config.intensity;
	}
}
