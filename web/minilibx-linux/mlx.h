#ifndef MLX_H
# define MLX_H

void	*mlx_init(void);
void	*mlx_new_window(void *mlx, int width, int height, char *title);
void	*mlx_new_image(void *mlx, int width, int height);
void	*mlx_xpm_file_to_image(void *mlx, char *path, int *width, int *height);
char	*mlx_get_data_addr(void *img, int *bpp, int *line, int *endian);
int		mlx_put_image_to_window(void *mlx, void *win, void *img, int x, int y);
int		mlx_string_put(void *mlx, void *win, int x, int y, int color, char *s);
int		mlx_hook(void *win, int event, int mask, int (*f)(), void *param);
int		mlx_loop_hook(void *mlx, int (*f)(), void *param);
int		mlx_loop(void *mlx);
int		mlx_destroy_image(void *mlx, void *img);
int		mlx_destroy_window(void *mlx, void *win);
int		mlx_destroy_display(void *mlx);

#endif
