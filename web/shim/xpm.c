#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "../minilibx-linux/mlx.h"
#include "mlx_web.h"

#define TRANSPARENT 0xFF000000u
#define MAX_KEY 2

static const struct
{
	const char	*name;
	uint32_t	value;
}	g_names[] = {{"none", TRANSPARENT}, {"black", 0}, {"white", 0xFFFFFF},
	{"red", 0xFF0000}, {"green", 0x00FF00}, {"blue", 0x0000FF},
	{"yellow", 0xFFFF00}, {"cyan", 0x00FFFF}, {"magenta", 0xFF00FF},
	{"gray", 0xBEBEBE}, {"grey", 0xBEBEBE},
	{"dimgray", 0x696969}, {"lightgray", 0xD3D3D3}, {"gainsboro", 0xDCDCDC}};

static char	*read_file(const char *path)
{
	FILE	*file;
	char	*text;
	long	size;

	file = fopen(path, "rb");
	if (!file)
		return (NULL);
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);
	text = malloc(size + 1);
	if (text)
		text[fread(text, 1, size, file)] = '\0';
	fclose(file);
	return (text);
}

/* Returns the next quoted string and moves the cursor past it. */
static char	*next_string(char **cursor)
{
	char	*start;
	char	*end;

	start = strchr(*cursor, '"');
	if (!start)
		return (NULL);
	end = strchr(++start, '"');
	if (!end)
		return (NULL);
	*end = '\0';
	*cursor = end + 1;
	return (start);
}

static uint32_t	parse_color_value(const char *text)
{
	int	level;

	if (*text == '#')
		return (strtoul(text + 1, NULL, 16) & 0xFFFFFF);
	for (size_t i = 0; i < sizeof(g_names) / sizeof(*g_names); i++)
		if (strcasecmp(text, g_names[i].name) == 0)
			return (g_names[i].value);
	if (sscanf(text, "gr%*1[ae]y%d", &level) == 1)
		return ((uint32_t)(level * 255 / 100.0 + 0.5) * 0x010101);
	fprintf(stderr, "xpm: unknown color %s\n", text);
	return (0);
}

/* "<key> c <color>", possibly with other visuals (m, g, s) around it. */
static uint32_t	parse_color_line(char *line)
{
	char	*kind;
	char	*value;

	kind = strtok(line, " \t");
	while (kind)
	{
		value = strtok(NULL, " \t");
		if (value && strcmp(kind, "c") == 0)
			return (parse_color_value(value));
		kind = strtok(NULL, " \t");
	}
	return (0);
}

static int	key_index(const char *key, int len)
{
	int	index;

	index = (unsigned char)key[0];
	if (len == 2)
		index = index << 8 | (unsigned char)key[1];
	return (index);
}

static bool	read_pixels(t_web_img *img, char *cursor, int count, int len)
{
	uint32_t	*colors;
	char		*line;
	bool		ok;

	colors = calloc(1 << (8 * len), sizeof(*colors));
	ok = colors != NULL;
	while (ok && count-- > 0)
	{
		line = next_string(&cursor);
		ok = line && strlen(line) > (size_t)len;
		if (ok)
			colors[key_index(line, len)] = parse_color_line(line + len);
	}
	for (int y = 0; ok && y < img->height; y++)
	{
		line = next_string(&cursor);
		ok = line && strlen(line) >= (size_t)img->width * len;
		for (int x = 0; ok && x < img->width; x++)
			img->pixels[y * img->width + x] = colors[key_index(line + x * len,
					len)];
	}
	free(colors);
	return (ok);
}

void	*mlx_xpm_file_to_image(void *mlx, char *path, int *width, int *height)
{
	t_web_img	*img;
	char		*text;
	char		*cursor;
	char		*header;
	int			count;
	int			len;

	img = NULL;
	text = read_file(path);
	cursor = text;
	header = NULL;
	if (text)
		header = next_string(&cursor);
	if (header && sscanf(header, "%d %d %d %d", width, height, &count, &len) == 4
		&& count > 0 && len > 0 && len <= MAX_KEY)
		img = mlx_new_image(mlx, *width, *height);
	if (img && !read_pixels(img, cursor, count, len))
	{
		mlx_destroy_image(mlx, img);
		img = NULL;
	}
	free(text);
	return (img);
}
