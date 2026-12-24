#include <emscripten.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../minilibx-linux/mlx.h"
#include "mlx_web.h"

#define KEY_PRESS 2
#define KEY_RELEASE 3
#define MOUSE_MOVE 6
#define MAX_HELD 16

/* Handlers are called with their real signature: WebAssembly traps on any other. */
typedef int	(*t_key_handler)(int, void *);
typedef int	(*t_mouse_handler)(int, int, void *);
typedef int	(*t_loop_handler)(void *);

static struct
{
	int				width;
	int				height;
	uint32_t		*frame;
	bool			dirty;
	bool			looping;
	t_key_handler	on_press;
	void			*press_param;
	t_key_handler	on_release;
	void			*release_param;
	t_mouse_handler	on_move;
	void			*move_param;
	t_loop_handler	on_loop;
	void			*loop_param;
	int				held[MAX_HELD];
}	g_web;

EM_JS(void, js_open, (int width, int height), {
	Module.canvas.width = width;
	Module.canvas.height = height;
	Module.screen = Module.canvas.getContext('2d', { alpha: false });
});

EM_JS(void, js_present, (const uint32_t *frame, int width, int height), {
	const bytes = HEAPU8.subarray(frame, frame + width * height * 4);
	const image = Module.screen.createImageData(width, height);
	image.data.set(bytes);
	Module.screen.putImageData(image, 0, 0);
});

EM_JS(void, js_text, (int x, int y, int color, const char *text), {
	Module.screen.font = '14px monospace';
	Module.screen.fillStyle = '#' + (color & 0xffffff).toString(16).padStart(6, '0');
	Module.screen.fillText(UTF8ToString(text), x, y);
});

static void	present(void)
{
	if (!g_web.dirty || !g_web.frame)
		return ;
	js_present(g_web.frame, g_web.width, g_web.height);
	g_web.dirty = false;
}

static void	tick(void)
{
	web_update_sound();
	if (web_is_paused())
		return ;
	if (g_web.on_loop)
		g_web.on_loop(g_web.loop_param);
	present();
}

bool	web_is_looping(void)
{
	return (g_web.looping);
}

static void	remember_key(int keysym, bool pressed)
{
	for (int i = 0; i < MAX_HELD; i++)
	{
		if (g_web.held[i] == keysym)
			g_web.held[i] = 0;
	}
	for (int i = 0; pressed && i < MAX_HELD; i++)
	{
		if (g_web.held[i])
			continue ;
		g_web.held[i] = keysym;
		return ;
	}
}

EMSCRIPTEN_KEEPALIVE void	web_key(int keysym, int pressed)
{
	if (!g_web.looping || web_is_paused())
		return ;
	remember_key(keysym, pressed);
	if (pressed && g_web.on_press)
		g_web.on_press(keysym, g_web.press_param);
	else if (!pressed && g_web.on_release)
		g_web.on_release(keysym, g_web.release_param);
}

/* The page holds the pointer: it gives distances, and the game expects a place on the screen. */
EMSCRIPTEN_KEEPALIVE void	web_look(int distance)
{
	if (g_web.looping && !web_is_paused() && g_web.on_move)
		g_web.on_move(g_web.width / 2 + distance, g_web.height / 2,
			g_web.move_param);
}

/* A key let go outside the page would otherwise stay down in the game. */
void	web_release_keys(void)
{
	for (int i = 0; i < MAX_HELD; i++)
	{
		if (g_web.held[i])
			web_key(g_web.held[i], 0);
	}
}

/* The game frees this handle itself after mlx_destroy_display. */
void	*mlx_init(void)
{
	return (malloc(1));
}

void	*mlx_new_window(void *mlx, int width, int height, char *title)
{
	(void)mlx;
	(void)title;
	g_web.width = width;
	g_web.height = height;
	g_web.frame = calloc((size_t)width * height, sizeof(uint32_t));
	if (!g_web.frame)
		return (NULL);
	js_open(width, height);
	g_web.dirty = true;
	return (&g_web);
}

void	*mlx_new_image(void *mlx, int width, int height)
{
	t_web_img	*img;

	(void)mlx;
	if (width <= 0 || height <= 0)
		return (NULL);
	img = malloc(sizeof(*img));
	if (!img)
		return (NULL);
	img->width = width;
	img->height = height;
	img->pixels = calloc((size_t)width * height, sizeof(uint32_t));
	if (!img->pixels)
		return (free(img), NULL);
	return (img);
}

char	*mlx_get_data_addr(void *img, int *bpp, int *line, int *endian)
{
	*bpp = 32;
	*line = ((t_web_img *)img)->width * 4;
	*endian = 0;
	return ((char *)((t_web_img *)img)->pixels);
}

/* Like X11, the copy ignores alpha; 0xRRGGBB becomes the canvas's RGBA bytes. */
int	mlx_put_image_to_window(void *mlx, void *win, void *ptr, int x, int y)
{
	const t_web_img	*img = ptr;
	uint32_t		color;

	(void)mlx;
	(void)win;
	for (int row = 0; row < img->height; row++)
	{
		if (y + row < 0 || y + row >= g_web.height)
			continue ;
		for (int col = 0; col < img->width; col++)
		{
			if (x + col < 0 || x + col >= g_web.width)
				continue ;
			color = img->pixels[row * img->width + col];
			g_web.frame[(y + row) * g_web.width + x + col] = 0xFF000000u
				| (color & 0xFF) << 16 | (color & 0xFF00) | (color >> 16 & 0xFF);
		}
	}
	g_web.dirty = true;
	return (0);
}

int	mlx_string_put(void *mlx, void *win, int x, int y, int color, char *s)
{
	(void)mlx;
	(void)win;
	present();
	js_text(x, y, color, s);
	return (0);
}

int	mlx_hook(void *win, int event, int mask, int (*f)(), void *param)
{
	(void)win;
	(void)mask;
	if (event == KEY_PRESS)
	{
		g_web.on_press = (t_key_handler)f;
		g_web.press_param = param;
	}
	else if (event == KEY_RELEASE)
	{
		g_web.on_release = (t_key_handler)f;
		g_web.release_param = param;
	}
	else if (event == MOUSE_MOVE)
	{
		g_web.on_move = (t_mouse_handler)f;
		g_web.move_param = param;
	}
	return (0);
}

int	mlx_loop_hook(void *mlx, int (*f)(), void *param)
{
	(void)mlx;
	g_web.on_loop = (t_loop_handler)f;
	g_web.loop_param = param;
	return (0);
}

/* The game calls this again from its key handlers: only the first call starts the loop. */
int	mlx_loop(void *mlx)
{
	(void)mlx;
	if (g_web.looping)
		return (0);
	g_web.looping = true;
	emscripten_set_main_loop(tick, 0, true);
	return (0);
}

int	mlx_destroy_image(void *mlx, void *img)
{
	(void)mlx;
	if (img)
		free(((t_web_img *)img)->pixels);
	free(img);
	return (0);
}

int	mlx_destroy_window(void *mlx, void *win)
{
	(void)mlx;
	(void)win;
	free(g_web.frame);
	g_web.frame = NULL;
	return (0);
}

int	mlx_destroy_display(void *mlx)
{
	(void)mlx;
	if (g_web.looping)
		emscripten_cancel_main_loop();
	memset(&g_web, 0, sizeof(g_web));
	return (0);
}
