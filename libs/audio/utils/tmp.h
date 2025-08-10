#ifndef TMP_H
# define TMP_H
# include "../dr_wave/my_dr_wav.h"
typedef struct e_tmp
{
	void	*audio_data;
	ALenum	format;
	ALsizei	frequency;
	ALsizei	size;
}	t_tmp;

#endif