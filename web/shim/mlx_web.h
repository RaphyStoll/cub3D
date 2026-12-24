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

bool	web_is_looping(void);
bool	web_is_paused(void);
void	web_key(int keysym, int pressed);
void	web_release_keys(void);
void	web_update_sound(void);
void	web_close_sound(void);

#endif
