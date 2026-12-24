#ifndef MLX_WEB_H
# define MLX_WEB_H

# include <stdbool.h>
# include <stdint.h>

typedef struct s_web_img
{
	int			width;
	int			height;
	uint32_t	*pixels;
}	t_web_img;

#endif
