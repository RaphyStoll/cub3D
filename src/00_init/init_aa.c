#include "cub3d.h"
#include "types.h"
#include <stdlib.h>

//? FXAA - Paramètres de qualité
#define FXAA_THRESHOLD_DEFAULT		0.063f		// Sensibilité détection bords
#define FXAA_REDUCE_MIN_DEFAULT		(1.0f / 128.0f)	// Réduction minimale
#define FXAA_REDUCE_MULTI_DEFAULT	(1.0f / 8.0f)	// Multiplicateur
#define FXAA_SPAN_MAX_DEFAULT		8.0f		// Portée maximale

//? TAA - Paramètres de blend et jitter
#define TAA_ALPHA_DEFAULT			0.15f		// Facteur de mélange
#define TAA_JITTER_SCALE_DEFAULT	0.5f		// Amplitude

//? MSAA - Nombre d'échantillons
#define MSAA_SAMPLES_DEFAULT		2		// 2x ou 4x

//? AA général - Intensité configurable
#define AA_INTENSITY_DEFAULT		1.0f		// Intensité globale

static t_config init_config();
static	t_stats	init_stats();
static	t_img	init_buff(t_data *data);

bool init_aa(t_data *data)
{
	data->aa.config = init_config();
	data->aa.stats = init_stats();
	data->aa.tmp_buf = init_buff(data);
	if (!data->aa.tmp_buf.addr)
		return false;
	return true;
}

static t_config init_config(void)
{
	t_config config;

	ft_memset(&config, 0, sizeof(t_config));
	config.type = BILINEAR;
	config.enabled = false;
	config.debug_mode = false;
	config.intensity = 1;
	config.f_intensity = AA_INTENSITY_DEFAULT;
	config.fxaa.threshold = FXAA_THRESHOLD_DEFAULT;
	config.fxaa.reduce_min = FXAA_REDUCE_MIN_DEFAULT;
	config.fxaa.reduce_multi = FXAA_REDUCE_MULTI_DEFAULT;
	config.fxaa.span_max = FXAA_SPAN_MAX_DEFAULT;
	config.taa.alpha = TAA_ALPHA_DEFAULT;
	config.taa.jitter_scale = TAA_JITTER_SCALE_DEFAULT;
	// config.taa.jitter_x = 0.0f;
	// config.taa.jitter_y = 0.0f;
	config.taa.frame_index = 0;
	config.taa.first_frame = true;
	config.msaa.samples = MSAA_SAMPLES_DEFAULT;
	return config;
}

static	t_stats	init_stats(void)
{
	t_stats stats;
	
	stats.frame_time_us = 0;
	stats.fps_impact = 0.0f;
	stats.current_algo = BILINEAR;
	return stats;
}

static	t_img	init_buff(t_data *data)
{
	t_img tmp_buf;

	tmp_buf.width = data->img.width;
	tmp_buf.height = data->img.height;
	tmp_buf.bits_per_pixel = data->img.bits_per_pixel;
	tmp_buf.line_length = data->img.line_length;
	tmp_buf.endian = data->img.endian;
	tmp_buf.img = mlx_new_image(data->mlx, tmp_buf.width, tmp_buf.height);
	if (!tmp_buf.img)
	{
		tmp_buf.addr = NULL;
		return tmp_buf;
	}
	tmp_buf.addr = mlx_get_data_addr(tmp_buf.img, &tmp_buf.bits_per_pixel,
		&tmp_buf.line_length, &tmp_buf.endian);
	return tmp_buf;
}
