/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_dump_pcm16.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 00:49:17 by raphalme          #+#    #+#             */
/*   Updated: 2025/08/26 01:25:56 by raphalme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../audio.h"
#include "../audio_utils.h"
#include "../../../includes/utils.h"
#include <stdlib.h>
#include <stdint.h>

#define ALMONO16 AL_FORMAT_MONO16
#define ALSTEREO16 AL_FORMAT_STEREO16
#define AUDIO_STAT "[AUDIO][STAT] min=%ld max=%ld avg_abs=%ld over %d sample \
(%.2f%% amplitude utilisé)\n"

static int	has_riff_header(const unsigned char *p, size_t size)
{
	if (!p || size < 4)
		return (0);
	if (p[0] == 'R' && p[1] == 'I' && p[2] == 'F' && p[3] == 'F')
		return (1);
	return (0);
}

static int	frames_to_show_calc(const t_buffer_data *buf, int total_samples)
{
	int	frames;
	int	max_frames;

	frames = 16;
	if (buf->format == AL_FORMAT_STEREO16)
		max_frames = total_samples / 2;
	else
		max_frames = total_samples;
	if (frames > max_frames)
		frames = max_frames;
	return (frames);
}

static void	print_samples(const t_buffer_data *buf,
		const int16_t *samples, int frames)
{
	int	i;

	if (buf->format == AL_FORMAT_STEREO16)
		ft_dprintf(1, "[AUDIO][DUMP] Premiers %d frames (stereo) :\n", frames);
	else
		ft_dprintf(1, "[AUDIO][DUMP] Premiers %d frames (MONO) :\n", frames);
	i = 0;
	while (i < frames)
	{
		if (buf->format == AL_FORMAT_STEREO16)
			ft_dprintf(1, "F%02d: L=%6d R=%6d\n",
				i, samples[i * 2], samples[i * 2 + 1]);
		else
			ft_dprintf(1, "F%02d: %6d\n", i, samples[i]);
		i++;
	}
}

static void	compute_stats(const int16_t *samples, int total_samples,
		t_pcm_stats *st)
{
	int		i;
	long	v;

	st->minv = 32767;
	st->maxv = -32768;
	st->acc = 0;
	st->limit = total_samples;
	if (st->limit > 2048)
		st->limit = 2048;
	i = 0;
	while (i < st->limit)
	{
		v = samples[i];
		if (v < st->minv)
			st->minv = v;
		if (v > st->maxv)
			st->maxv = v;
		if (v < 0)
			v = -v;
		st->acc += v;
		i++;
	}
}

void	debug_dump_pcm16(const t_buffer_data *buf_data)
{
	const int16_t	*samples;
	int				total_samples;
	int				frames;
	t_pcm_stats		st;

	if (!buf_data || !buf_data->audio_data)
		return ;
	if (has_riff_header((const unsigned char *)buf_data->audio_data,
			buf_data->size))
		ft_dprintf(2, "[AUDIO][WARN] PCM data semble contenir entête RIFF !\n");
	if (buf_data->format != ALMONO16 && buf_data->format != ALSTEREO16)
	{
		ft_dprintf(1, "[AUDIO][DEBUG] Dump PCM ignoré (format=%d pas 16-bit)\n",
			buf_data->format);
		return ;
	}
	samples = (const int16_t *)buf_data->audio_data;
	total_samples = (int)(buf_data->size / 2);
	frames = frames_to_show_calc(buf_data, total_samples);
	print_samples(buf_data, samples, frames);
	compute_stats(samples, total_samples, &st);
	if (st.limit > 0)
		ft_dprintf(1, AUDIO_STAT, st.minv, st.maxv, (st.acc / st.limit),
			st.limit, (st.maxv - st.minv) / 655.35f);
}
