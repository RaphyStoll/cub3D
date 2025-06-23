#ifndef PARSER_H
# define PARSER_H

# include "../libs/libft/includes/libft.h"
# include <fcntl.h>
# include <stdio.h>

# define DEBUG 1

struct s_data;
typedef struct s_data t_data;

typedef struct s_rgb
{
    int r;
    int g;
    int b;
} t_rgb;

typedef struct s_map_data
{
    char    *north_texture;
    char    *south_texture;
    char    *west_texture;
    char    *east_texture;
    t_rgb   floor_color;
    t_rgb   ceiling_color;
    char    **map;
    int     width;
    int     height;
    int     player_x;
    int     player_y;
    char    player_dir;
} t_map_data;

int         parser(const char *filename, t_data *data);
t_map_data  *parse_map(const char *filename);
void        free_map_data(t_map_data *data);
int         validate_map(char **map, t_map_data *data);
int         check_borders(char **map, int height, int width);
int         check_player_position(char **map, t_map_data *data);
int         parse_texture_path(char *line, char **texture_path);
int         parse_color(char *line, t_rgb *color);
int         is_map_line(char *line);
char        **read_map_grid(int fd, int *height, int *width);

#endif
